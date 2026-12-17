#pragma once

#include "core/types.h"
#include "providers/provider.h"
#include "router/failover.h"
#include <memory>
#include <vector>
#include <string>
#include <mutex>

namespace omniagent::router {

class Router {
public:
    static Router& instance();

    bool initialize(const RoutingConfig& config,
                    std::shared_ptr<Strategy> strategy,
                    AdapterFactory adapter_factory);

    providers::ChatResponse chat(const providers::ChatRequest& req,
                      const std::vector<ProviderEntry>& eligible,
                      bool sensitive = false);

    const std::vector<FailoverAttempt>& last_attempts() const;

    void set_strategy(std::shared_ptr<Strategy> strategy);
    void set_config(const RoutingConfig& config);

    RoutingConfig config() const { return config_; }

private:
    Router() = default;
    std::unique_ptr<FailoverEngine> engine_;
    RoutingConfig config_;
    std::shared_ptr<Strategy> strategy_;
    std::shared_ptr<KeyRotation> key_rotation_;
    std::shared_ptr<HealthTracker> health_;
    AdapterFactory adapter_factory_;
    mutable std::mutex mutex_;
};

} // namespace omniagent::router
