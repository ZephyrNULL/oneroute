#pragma once

#include <string>
#include <string_view>
#include <vector>
#include <map>
#include <mutex>
#include <optional>
#include <cstdint>

namespace omniagent::router {

// Manages multiple API keys per provider with rotation.
class KeyRotation {
public:
    struct KeyInfo {
        std::string alias;
        std::string secret_ref; // opaque handle
        bool active = true;
        uint32_t consecutive_failures = 0;
    };

    void add_key(std::string_view provider_id, KeyInfo key);
    std::optional<KeyInfo> next_key(std::string_view provider_id);
    void mark_failure(std::string_view provider_id, std::string_view key_alias);
    void mark_success(std::string_view provider_id, std::string_view key_alias);
    std::vector<KeyInfo> keys_for(std::string_view provider_id) const;

private:
    std::map<std::string, std::vector<KeyInfo>> keys_;
    std::map<std::string, size_t> rotation_index_;
    mutable std::mutex mutex_;
};

} // namespace omniagent::router
