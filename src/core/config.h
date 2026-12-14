#pragma once

#include "core/types.h"
#include <nlohmann/json.hpp>
#include <mutex>
#include <string>

namespace omniagent::core {

class Config {
public:
    static Config& instance();

    bool load(const std::string& path);
    bool load_json(const nlohmann::json& j);
    nlohmann::json to_json() const;

    const RoutingConfig& routing() const { return routing_; }
    void set_routing(RoutingConfig cfg);

    std::string data_dir() const { return data_dir_; }
    void set_data_dir(std::string dir) { data_dir_ = std::move(dir); }

    uint32_t http_timeout_ms() const { return http_timeout_ms_; }
    void set_http_timeout_ms(uint32_t v) { http_timeout_ms_ = v; }

    bool gateway_enabled() const { return gateway_enabled_; }
    void set_gateway_enabled(bool v) { gateway_enabled_ = v; }

    uint16_t gateway_port() const { return gateway_port_; }
    void set_gateway_port(uint16_t v) { gateway_port_ = v; }

    std::string gateway_api_key() const { return gateway_api_key_; }
    void set_gateway_api_key(std::string k) { gateway_api_key_ = std::move(k); }

    bool failover_warning_shown() const { return failover_warning_shown_; }
    void set_failover_warning_shown(bool v) { failover_warning_shown_ = v; }

    bool sensitive_mode() const { return sensitive_mode_; }
    void set_sensitive_mode(bool v) { sensitive_mode_ = v; }

private:
    Config() = default;
    RoutingConfig routing_;
    std::string data_dir_;
    uint32_t http_timeout_ms_ = 30000;
    bool gateway_enabled_ = false;
    uint16_t gateway_port_ = 8765;
    std::string gateway_api_key_;
    bool failover_warning_shown_ = false;
    bool sensitive_mode_ = false;
    mutable std::mutex mutex_;
};

} // namespace omniagent::core
