#include "providers/registry.h"
#include "core/logging.h"
#include <fstream>
#include <sstream>
#include <algorithm>
#include <set>

namespace omniagent::providers {

Registry& Registry::instance() {
    static Registry reg;
    return reg;
}

bool Registry::load_directory(std::string_view dir_path) {
    // Use directory iteration
    namespace fs = std::filesystem;
    std::error_code ec;
    for (auto& entry : fs::directory_iterator(dir_path, ec)) {
        if (ec) break;
        if (entry.is_regular_file() && entry.path().extension() == ".json") {
            load_file(entry.path().string());
        }
    }
    return true;
}

bool Registry::load_file(std::string_view file_path) {
    std::ifstream f{std::string(file_path)};
    if (!f.is_open()) {
        core::Logging::logger()->warn("Cannot open provider file: {}", file_path);
        return false;
    }
    std::stringstream ss;
    ss << f.rdbuf();
    try {
        auto j = nlohmann::json::parse(ss.str());
        if (j.is_array()) {
            for (auto& item : j) {
                load_json(item);
            }
        } else {
            load_json(j);
        }
    } catch (const std::exception& e) {
        core::Logging::logger()->error("Failed to parse provider file {}: {}", file_path, e.what());
        return false;
    }
    return true;
}

bool Registry::load_json(const nlohmann::json& j) {
    ProviderEntry entry;
    if (!parse_provider(j, entry)) return false;
    auto err = validate(entry);
    if (err) {
        core::Logging::logger()->warn("Invalid provider {}: {}", entry.id, *err);
        return false;
    }
    std::lock_guard<std::mutex> lock(mutex_);
    providers_[entry.id] = std::move(entry);
    return true;
}

std::optional<ProviderEntry> Registry::get(std::string_view id) const {
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = providers_.find(std::string(id));
    if (it == providers_.end()) return std::nullopt;
    return it->second;
}

std::vector<ProviderEntry> Registry::all() const {
    std::lock_guard<std::mutex> lock(mutex_);
    std::vector<ProviderEntry> result;
    result.reserve(providers_.size());
    for (auto& [_, p] : providers_) result.push_back(p);
    return result;
}

std::vector<ProviderEntry> Registry::by_tier(ProviderTier tier) const {
    std::lock_guard<std::mutex> lock(mutex_);
    std::vector<ProviderEntry> result;
    for (auto& [_, p] : providers_) {
        if (p.tier == tier) result.push_back(p);
    }
    return result;
}

std::vector<ProviderEntry> Registry::by_capability(Capability cap) const {
    std::lock_guard<std::mutex> lock(mutex_);
    std::vector<ProviderEntry> result;
    for (auto& [_, p] : providers_) {
        if ((p.capabilities & cap) == cap) result.push_back(p);
    }
    return result;
}

std::vector<ProviderEntry> Registry::free_providers() const {
    return by_tier(ProviderTier::Free);
}

size_t Registry::count() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return providers_.size();
}

std::optional<std::string> Registry::validate(const ProviderEntry& entry) {
    if (entry.id.empty()) return "id is required";
    if (entry.display_name.empty()) return "display_name is required";
    if (entry.base_url.empty()) return "base_url is required";
    if (entry.models.empty() && entry.static_models.empty() && entry.models_endpoint.empty())
        return "at least one model source is required";
    return std::nullopt;
}

bool Registry::export_file(std::string_view file_path) const {
    std::lock_guard<std::mutex> lock(mutex_);
    nlohmann::json arr = nlohmann::json::array();
    for (auto& [_, p] : providers_) {
        nlohmann::json j;
        j["id"] = p.id;
        j["display_name"] = p.display_name;
        j["base_url"] = p.base_url;
        j["auth"] = p.auth == AuthType::Bearer ? "bearer" :
                    p.auth == AuthType::Header ? "header" :
                    p.auth == AuthType::Query ? "query" :
                    p.auth == AuthType::None ? "none" : "oauth";
        j["api_format"] = p.format == ApiFormat::OpenAICompatible ? "openai-compatible" :
                          p.format == ApiFormat::Anthropic ? "anthropic" :
                          p.format == ApiFormat::Gemini ? "gemini" :
                          p.format == ApiFormat::Cohere ? "cohere" :
                          p.format == ApiFormat::Ollama ? "ollama" :
                          p.format == ApiFormat::AzureOpenAI ? "azure-openai" :
                          p.format == ApiFormat::Bedrock ? "bedrock" : "custom";
        arr.push_back(j);
    }
    std::ofstream f{std::string(file_path)};
    if (!f) return false;
    f << arr.dump(2);
    return true;
}

bool Registry::import_file(std::string_view file_path) {
    return load_file(file_path);
}

bool Registry::add_provider(ProviderEntry entry) {
    auto err = validate(entry);
    if (err) return false;
    std::lock_guard<std::mutex> lock(mutex_);
    providers_[entry.id] = std::move(entry);
    return true;
}

void Registry::set_verified(std::string_view id, bool verified) {
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = providers_.find(std::string(id));
    if (it != providers_.end()) it->second.verified = verified;
}

bool Registry::parse_provider(const nlohmann::json& j, ProviderEntry& out) {
    out.id = j.value("id", "");
    out.display_name = j.value("display_name", "");
    out.base_url = j.value("base_url", "");
    out.auth = parse_auth(j.value("auth", std::string("bearer")));
    out.format = parse_format(j.value("api_format", std::string("openai-compatible")));
    if (j.contains("auth_headers") && j["auth_headers"].is_object()) {
        for (auto& [k, v] : j["auth_headers"].items()) {
            out.auth_headers.push_back(k + "=" + v.get<std::string>());
        }
    }
    out.query_param = j.value("query_param", std::string(""));
    if (j.contains("models_endpoint")) {
        if (j["models_endpoint"].is_string()) {
            out.models_endpoint.push_back(j["models_endpoint"].get<std::string>());
        } else if (j["models_endpoint"].is_array()) {
            for (auto& e : j["models_endpoint"]) {
                out.models_endpoint.push_back(e.get<std::string>());
            }
        }
    }
    if (j.contains("static_models") && j["static_models"].is_array()) {
        for (auto& m : j["static_models"]) {
            out.static_models.push_back(m.get<std::string>());
        }
    }
    if (j.contains("models") && j["models"].is_array()) {
        for (auto& m : j["models"]) {
            ModelInfo mi;
            mi.id = m.value("id", "");
            mi.name = m.value("name", mi.id);
            mi.context_window = m.value("context_window", 4096u);
            mi.input_price_per_1k = m.value("input_price_per_1k", 0.0);
            mi.output_price_per_1k = m.value("output_price_per_1k", 0.0);
            mi.verified = m.value("verified", false);
            if (m.contains("capabilities")) {
                for (auto& c : m["capabilities"]) {
                    mi.capabilities = mi.capabilities | parse_capability(c.get<std::string>());
                }
            }
            out.models[mi.id] = std::move(mi);
        }
    }
    out.tier = parse_tier(j.value("pricing_tier", std::string("unknown")));
    out.rate_limit_rpm = j.value("rate_limit_rpm", 0u);
    if (j.contains("capabilities")) {
        for (auto& c : j["capabilities"]) {
            out.capabilities = out.capabilities | parse_capability(c.get<std::string>());
        }
    }
    out.allow_failover_target = j.value("allow_failover_target", true);
    out.data_sensitivity = parse_sensitivity(j.value("data_sensitivity", std::string("any")));
    out.verified = j.value("verified", false);
    out.local_only = j.value("local_only", false);
    return true;
}

ProviderTier Registry::parse_tier(std::string_view s) {
    if (s == "free") return ProviderTier::Free;
    if (s == "freemium") return ProviderTier::Freemium;
    if (s == "paid") return ProviderTier::Paid;
    if (s == "local") return ProviderTier::Local;
    return ProviderTier::Unknown;
}

AuthType Registry::parse_auth(std::string_view s) {
    if (s == "bearer") return AuthType::Bearer;
    if (s == "header") return AuthType::Header;
    if (s == "query") return AuthType::Query;
    if (s == "none") return AuthType::None;
    if (s == "oauth") return AuthType::OAuth;
    return AuthType::Bearer;
}

ApiFormat Registry::parse_format(std::string_view s) {
    if (s == "openai-compatible") return ApiFormat::OpenAICompatible;
    if (s == "anthropic") return ApiFormat::Anthropic;
    if (s == "gemini") return ApiFormat::Gemini;
    if (s == "cohere") return ApiFormat::Cohere;
    if (s == "ollama") return ApiFormat::Ollama;
    if (s == "azure-openai") return ApiFormat::AzureOpenAI;
    if (s == "bedrock") return ApiFormat::Bedrock;
    return ApiFormat::Custom;
}

Capability Registry::parse_capability(std::string_view s) {
    if (s == "chat") return Capability::Chat;
    if (s == "vision") return Capability::Vision;
    if (s == "tools") return Capability::Tools;
    if (s == "embeddings") return Capability::Embeddings;
    if (s == "streaming") return Capability::Streaming;
    if (s == "json-mode") return Capability::JsonMode;
    return Capability::None;
}

DataSensitivity Registry::parse_sensitivity(std::string_view s) {
    if (s == "local-only") return DataSensitivity::LocalOnly;
    if (s == "trusted") return DataSensitivity::Trusted;
    if (s == "any") return DataSensitivity::Any;
    return DataSensitivity::Any;
}

} // namespace omniagent::providers
