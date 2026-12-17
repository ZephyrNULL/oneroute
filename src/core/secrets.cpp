#include "core/secrets.h"
#include "core/logging.h"
#include <nlohmann/json.hpp>
#include <openssl/evp.h>
#include <openssl/rand.h>
#include <openssl/err.h>
#include <fstream>
#include <sstream>
#include <map>
#include <cstring>
#include <string>
#include <algorithm>
#include <cstdint>

#if defined(_WIN32)
#include <windows.h>
#include <dpapi.h>
#pragma comment(lib, "crypt32.lib")
#pragma comment(lib, "advapi32.lib")
#endif

namespace omniagent::core {

namespace {

std::string hex_encode(const uint8_t* data, size_t len) {
    static const char* hex = "0123456789abcdef";
    std::string out;
    out.reserve(len * 2);
    for (size_t i = 0; i < len; ++i) {
        out += hex[(data[i] >> 4) & 0xF];
        out += hex[data[i] & 0xF];
    }
    return out;
}

bool hex_decode(std::string_view hex, std::vector<uint8_t>& out) {
    if (hex.size() % 2 != 0) return false;
    out.resize(hex.size() / 2);
    for (size_t i = 0; i < hex.size(); i += 2) {
        uint8_t v = 0;
        for (int j = 0; j < 2; ++j) {
            char c = hex[i + j];
            uint8_t nibble;
            if (c >= '0' && c <= '9') nibble = c - '0';
            else if (c >= 'a' && c <= 'f') nibble = c - 'a' + 10;
            else if (c >= 'A' && c <= 'F') nibble = c - 'A' + 10;
            else return false;
            v = (v << 4) | nibble;
        }
        out[i / 2] = v;
    }
    return true;
}

std::vector<uint8_t> derive_key(std::string_view passphrase,
                                std::string_view salt,
                                size_t key_len) {
    std::vector<uint8_t> key(key_len);
    if (PKCS5_PBKDF2_HMAC(passphrase.data(), static_cast<int>(passphrase.size()),
                         reinterpret_cast<const uint8_t*>(salt.data()),
                         static_cast<int>(salt.size()),
                         200000, EVP_sha256(), key_len, key.data()) == 1) {
        return key;
    }
    return {};
}

std::string random_hex(size_t bytes) {
    std::vector<uint8_t> buf(bytes);
    if (RAND_bytes(buf.data(), static_cast<int>(buf.size())) != 1) return {};
    return hex_encode(buf.data(), buf.size());
}

std::string aes_gcm_encrypt(std::string_view plaintext,
                            std::string_view key_hex,
                            std::string_view nonce_hex) {
    std::vector<uint8_t> key, nonce;
    hex_decode(key_hex, key);
    hex_decode(nonce_hex, nonce);

    EVP_CIPHER_CTX* ctx = EVP_CIPHER_CTX_new();
    EVP_EncryptInit_ex(ctx, EVP_aes_256_gcm(), nullptr, nullptr, nullptr);
    EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_GCM_SET_IVLEN, static_cast<int>(nonce.size()), nullptr);
    EVP_EncryptInit_ex(ctx, nullptr, nullptr, key.data(), nonce.data());

    std::vector<uint8_t> ct(plaintext.size() + 16);
    int len = 0;
    EVP_EncryptUpdate(ctx, ct.data(), &len, reinterpret_cast<const uint8_t*>(plaintext.data()),
                      static_cast<int>(plaintext.size()));
    int ct_len = len;
    EVP_EncryptFinal_ex(ctx, ct.data() + len, &len);
    ct_len += len;

    uint8_t tag[16];
    EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_GCM_GET_TAG, 16, tag);
    EVP_CIPHER_CTX_free(ctx);

    // Format: nonce_hex(24) + tag_hex(32) + ct_hex
    return std::string(nonce_hex) + hex_encode(tag, 16) + hex_encode(ct.data(), ct_len);
}

std::string aes_gcm_decrypt(std::string_view ciphertext_bundle,
                            std::string_view key_hex) {
    if (ciphertext_bundle.size() < 56) return {}; // nonce(24) + tag(32) minimum
    std::string nonce_hex(ciphertext_bundle.substr(0, 24));
    std::string tag_hex(ciphertext_bundle.substr(24, 32));
    std::string ct_hex(ciphertext_bundle.substr(56));

    std::vector<uint8_t> key, nonce, tag, ct;
    hex_decode(key_hex, key);
    hex_decode(nonce_hex, nonce);
    hex_decode(tag_hex, tag);
    hex_decode(ct_hex, ct);

    EVP_CIPHER_CTX* ctx = EVP_CIPHER_CTX_new();
    EVP_DecryptInit_ex(ctx, EVP_aes_256_gcm(), nullptr, nullptr, nullptr);
    EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_GCM_SET_IVLEN, static_cast<int>(nonce.size()), nullptr);
    EVP_DecryptInit_ex(ctx, nullptr, nullptr, key.data(), nonce.data());

    std::vector<uint8_t> pt(ct.size());
    int len = 0;
    EVP_DecryptUpdate(ctx, pt.data(), &len, ct.data(), static_cast<int>(ct.size()));
    int pt_len = len;

    EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_GCM_SET_TAG, 16, tag.data());
    int rc = EVP_DecryptFinal_ex(ctx, pt.data() + len, &len);
    EVP_CIPHER_CTX_free(ctx);

    if (rc != 1) return {};
    pt_len += len;
    return std::string(pt.begin(), pt.begin() + pt_len);
}

} // anonymous namespace

struct SecretStore::Impl {
    std::string vault_path;
    std::string key_hex;
    std::string vault_enc;
    bool has_vault = false;

    struct SecretEntry {
        std::string provider_id;
        std::string key_alias;
        std::string encrypted_value; // AES-GCM bundle (hex string)
    };
    std::map<std::string, SecretEntry> entries_;

    bool load_vault_from_disk();
    bool save_vault_to_disk();
    std::string encrypt_vault();
    bool decrypt_vault(std::string_view encrypted);
};

bool SecretStore::Impl::load_vault_from_disk() {
    std::ifstream f(vault_path, std::ios::binary);
    if (!f) return false;
    std::stringstream ss;
    ss << f.rdbuf();
    vault_enc = ss.str();
    has_vault = !vault_enc.empty();
    return has_vault;
}

bool SecretStore::Impl::save_vault_to_disk() {
    std::ofstream f(vault_path, std::ios::binary | std::ios::trunc);
    if (!f) return false;
    f.write(vault_enc.data(), static_cast<std::streamsize>(vault_enc.size()));
    return f.good();
}

std::string SecretStore::Impl::encrypt_vault() {
    nlohmann::json j;
    for (auto& [ref, entry] : entries_) {
        j[ref]["provider_id"] = entry.provider_id;
        j[ref]["key_alias"] = entry.key_alias;
        j[ref]["encrypted_value"] = entry.encrypted_value;
    }
    std::string plaintext = j.dump();
    std::string nonce_hex = random_hex(12);
    return aes_gcm_encrypt(plaintext, key_hex, nonce_hex);
}

bool SecretStore::Impl::decrypt_vault(std::string_view encrypted) {
    std::string plaintext = aes_gcm_decrypt(encrypted, key_hex);
    if (plaintext.empty()) return false;
    try {
        auto j = nlohmann::json::parse(plaintext);
        entries_.clear();
        for (auto& [ref, val] : j.items()) {
            SecretEntry e;
            e.provider_id = val.value("provider_id", "");
            e.key_alias = val.value("key_alias", "");
            e.encrypted_value = val.value("encrypted_value", "");
            entries_[ref] = std::move(e);
        }
    } catch (...) {
        return false;
    }
    return true;
}

SecretStore& SecretStore::instance() {
    static SecretStore store;
    return store;
}

SecretStore::~SecretStore() = default;

bool SecretStore::initialize(std::string_view vault_path) {
    impl_ = std::make_unique<Impl>();
    impl_->vault_path = std::string(vault_path);
    impl_->load_vault_from_disk();
    unlocked_ = false;
    return true;
}

bool SecretStore::unlock(std::string_view passphrase) {
    if (!impl_) return false;
    std::string salt = "omniagent-vault-salt-" + impl_->vault_path;
    auto key = derive_key(passphrase, salt, 32);
    if (key.empty()) return false;
    impl_->key_hex = hex_encode(key.data(), key.size());

    if (impl_->has_vault) {
        if (!impl_->decrypt_vault(impl_->vault_enc)) return false;
    }
    unlocked_ = true;
    return true;
}

void SecretStore::lock() {
    unlocked_ = false;
    if (impl_) impl_->key_hex.clear();
}

std::string SecretStore::store(std::string_view provider_id,
                                std::string_view key_alias,
                                std::string_view secret) {
    if (!unlocked_ || !impl_) return {};

#if defined(_WIN32)
    // Try Windows DPAPI first
    DATA_BLOB in{}, out{};
    in.cbData = secret.size();
    in.pbData = const_cast<uint8_t*>(reinterpret_cast<const uint8_t*>(secret.data()));
    if (CryptProtectData(&in, L"OmniAgent Secret", nullptr, nullptr, nullptr, 0, &out)) {
        std::string dpapi_blob(reinterpret_cast<const char*>(out.pbData), out.cbData);
        LocalFree(out.pbData);
        std::string ref = "dpapi:" + random_hex(16);
        Impl::SecretEntry e;
        e.provider_id = provider_id;
        e.key_alias = key_alias;
        e.encrypted_value = dpapi_blob; // raw DPAPI blob, OS-protected
        impl_->entries_[ref] = std::move(e);
        impl_->save_vault_to_disk();
        return ref;
    }
#elif defined(__linux__)
    // libsecret integration would go here
#endif

    // Fallback: AES-256-GCM encrypted file (cross-platform)
    std::string nonce_hex = random_hex(12);
    std::string bundle = aes_gcm_encrypt(secret, impl_->key_hex, nonce_hex);
    std::string ref = "aesgcm:" + random_hex(16);
    Impl::SecretEntry e;
    e.provider_id = provider_id;
    e.key_alias = key_alias;
    e.encrypted_value = bundle;
    impl_->entries_[ref] = std::move(e);
    impl_->save_vault_to_disk();
    return ref;
}

std::optional<std::string> SecretStore::retrieve(std::string_view ref) {
    if (!unlocked_ || !impl_) return std::nullopt;
    auto it = impl_->entries_.find(std::string(ref));
    if (it == impl_->entries_.end()) return std::nullopt;

    auto& e = it->second;

    // Try AES-GCM decryption first
    std::string pt = aes_gcm_decrypt(e.encrypted_value, impl_->key_hex);
    if (!pt.empty()) return pt;

    // Try DPAPI on Windows (for DPAPI-stored blobs)
#if defined(_WIN32)
    DATA_BLOB in{}, out{};
    in.cbData = e.encrypted_value.size();
    in.pbData = const_cast<uint8_t*>(reinterpret_cast<const uint8_t*>(e.encrypted_value.data()));
    if (CryptUnprotectData(&in, nullptr, nullptr, nullptr, nullptr, 0, &out)) {
        std::string result(reinterpret_cast<const char*>(out.pbData), out.cbData);
        LocalFree(out.pbData);
        return result;
    }
#endif
    return std::nullopt;
}

bool SecretStore::remove(std::string_view ref) {
    if (!unlocked_ || !impl_) return false;
    auto it = impl_->entries_.find(std::string(ref));
    if (it == impl_->entries_.end()) return false;
    impl_->entries_.erase(it);
    return impl_->save_vault_to_disk();
}

std::vector<std::string> SecretStore::list_for_provider(std::string_view provider_id) {
    std::vector<std::string> refs;
    if (!impl_) return refs;
    for (auto& [ref, entry] : impl_->entries_) {
        if (entry.provider_id == provider_id) refs.push_back(ref);
    }
    return refs;
}

bool SecretStore::change_passphrase(std::string_view old_pass,
                                     std::string_view new_pass) {
    (void)old_pass;
    if (!unlocked_ || !impl_) return false;
    std::string salt = "omniagent-vault-salt-" + impl_->vault_path;
    auto key = derive_key(new_pass, salt, 32);
    if (key.empty()) return false;
    impl_->key_hex = hex_encode(key.data(), key.size());
    return impl_->save_vault_to_disk();
}

} // namespace omniagent::core
