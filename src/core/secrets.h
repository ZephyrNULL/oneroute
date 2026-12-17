#pragma once

#include <string>
#include <string_view>
#include <optional>
#include <vector>
#include <memory>

namespace omniagent::core {

// Opaque handle to a stored secret. The plaintext value is never held
// longer than necessary and is redacted in all logging/UI.
class SecretStore {
public:
    static SecretStore& instance();

    // Initialize the store. On first call with no existing vault, create one.
    bool initialize(std::string_view vault_path);

    // Store a secret. Returns a reference handle.
    std::string store(std::string_view provider_id,
                      std::string_view key_alias,
                      std::string_view secret);

    // Retrieve a secret. Returns nullopt if not found.
    std::optional<std::string> retrieve(std::string_view ref);

    // Remove a secret by reference.
    bool remove(std::string_view ref);

    // List all stored references for a provider.
    std::vector<std::string> list_for_provider(std::string_view provider_id);

    // Change the vault passphrase (re-encrypts all secrets).
    bool change_passphrase(std::string_view old_pass, std::string_view new_pass);

    // Check if a vault exists and is unlocked.
    bool is_unlocked() const { return unlocked_; }

    // Unlock the vault with a passphrase.
    bool unlock(std::string_view passphrase);

    // Lock the vault (clear in-memory keys).
    void lock();

private:
    SecretStore() = default;
    ~SecretStore();

    struct Impl;
    std::unique_ptr<Impl> impl_;
    bool unlocked_ = false;
};

} // namespace omniagent::core
