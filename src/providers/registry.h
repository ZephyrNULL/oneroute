#pragma once

#include "core/types.h"
#include <nlohmann/json.hpp>
#include <string>
#include <vector>
#include <map>
#include <optional>
#include <mutex>

namespace omniagent::providers {

class Registry {
public:
    static Registry& instance();

    // Load all provider JSON files from a directory.
    bool load_directory(std::string_view dir_path);

    // Load a single provider JSON file.
    bool load_file(std::string_view file_path);

    // Load from JSON value (single provider).
    bool load_json(const nlohmann::json& j);

    std::optional<ProviderEntry> get(std::string_view id) const;
    std::vector<ProviderEntry> all() const;
    std::vector<ProviderEntry> by_tier(ProviderTier tier) const;
    std::vector<ProviderEntry> by_capability(Capability cap) const;
    std::vector<ProviderEntry> free_providers() const;
    size_t count() const;

    // Validate a provider entry. Returns empty if valid, error message if not.
    static std::optional<std::string> validate(const ProviderEntry& entry);

    // Import/export registry
    bool export_file(std::string_view file_path) const;
    bool import_file(std::string_view file_path);

    // Add a custom provider from UI
    bool add_provider(ProviderEntry entry);

    void set_verified(std::string_view id, bool verified);

private:
    Registry() = default;
    std::map<std::string, ProviderEntry> providers_;
    mutable std::mutex mutex_;

    bool parse_provider(const nlohmann::json& j, ProviderEntry& out);
    ProviderTier parse_tier(std::string_view s);
    AuthType parse_auth(std::string_view s);
    ApiFormat parse_format(std::string_view s);
    Capability parse_capability(std::string_view s);
    DataSensitivity parse_sensitivity(std::string_view s);
};

} // namespace omniagent::providers
