#include "router/key_rotation.h"

namespace omniagent::router {

void KeyRotation::add_key(std::string_view provider_id, KeyInfo key) {
    std::lock_guard<std::mutex> lock(mutex_);
    keys_[std::string(provider_id)].push_back(std::move(key));
}

std::optional<KeyRotation::KeyInfo> KeyRotation::next_key(std::string_view provider_id) {
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = keys_.find(std::string(provider_id));
    if (it == keys_.end() || it->second.empty()) return std::nullopt;
    auto& vec = it->second;
    size_t& idx = rotation_index_[std::string(provider_id)];
    for (size_t i = 0; i < vec.size(); ++i) {
        size_t pos = (idx + i) % vec.size();
        if (vec[pos].active && vec[pos].consecutive_failures < 3) {
            idx = (pos + 1) % vec.size();
            return vec[pos];
        }
    }
    // All keys failed; return the first active one
    for (auto& k : vec) {
        if (k.active) return k;
    }
    return std::nullopt;
}

void KeyRotation::mark_failure(std::string_view provider_id, std::string_view key_alias) {
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = keys_.find(std::string(provider_id));
    if (it == keys_.end()) return;
    for (auto& k : it->second) {
        if (k.alias == key_alias) {
            k.consecutive_failures++;
            if (k.consecutive_failures >= 3) k.active = false;
            break;
        }
    }
}

void KeyRotation::mark_success(std::string_view provider_id, std::string_view key_alias) {
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = keys_.find(std::string(provider_id));
    if (it == keys_.end()) return;
    for (auto& k : it->second) {
        if (k.alias == key_alias) {
            k.consecutive_failures = 0;
            k.active = true;
            break;
        }
    }
}

std::vector<KeyRotation::KeyInfo> KeyRotation::keys_for(std::string_view provider_id) const {
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = keys_.find(std::string(provider_id));
    if (it == keys_.end()) return {};
    return it->second;
}

} // namespace omniagent::router
