#include "router/router.h"

namespace omniagent::router {

Router& Router::instance() {
    static Router r;
    return r;
}

bool Router::initialize(const RoutingConfig& config,
                         std::shared_ptr<Strategy> strategy,
                         AdapterFactory adapter_factory) {
    std::lock_guard<std::mutex> lock(mutex_);
    config_ = config;
    strategy_ = std::move(strategy);
    adapter_factory_ = std::move(adapter_factory);
    key_rotation_ = std::make_shared<KeyRotation>();
    health_ = std::make_shared<HealthTracker>();
    engine_ = std::make_unique<FailoverEngine>(config_, strategy_, key_rotation_,
                                                health_, adapter_factory_);
    return engine_ != nullptr;
}

providers::ChatResponse Router::chat(const providers::ChatRequest& req,
                           const std::vector<ProviderEntry>& eligible,
                           bool sensitive) {
    std::lock_guard<std::mutex> lock(mutex_);
    if (!engine_) {
        providers::ChatResponse r;
        r.error = "Router not initialized";
        return r;
    }
    return engine_->execute(req, eligible, sensitive);
}

const std::vector<FailoverAttempt>& Router::last_attempts() const {
    static std::vector<FailoverAttempt> empty;
    if (!engine_) return empty;
    return engine_->last_attempts();
}

void Router::set_strategy(std::shared_ptr<Strategy> strategy) {
    std::lock_guard<std::mutex> lock(mutex_);
    strategy_ = std::move(strategy);
    if (engine_) {
        // Re-create engine with new strategy - simplified: recreate
        key_rotation_ = std::make_shared<KeyRotation>();
        health_ = std::make_shared<HealthTracker>();
        engine_ = std::make_unique<FailoverEngine>(config_, strategy_, key_rotation_,
                                                    health_, adapter_factory_);
    }
}

void Router::set_config(const RoutingConfig& config) {
    std::lock_guard<std::mutex> lock(mutex_);
    config_ = config;
    if (engine_) {
        key_rotation_ = std::make_shared<KeyRotation>();
        health_ = std::make_shared<HealthTracker>();
        engine_ = std::make_unique<FailoverEngine>(config_, strategy_, key_rotation_,
                                                    health_, adapter_factory_);
    }
}

} // namespace omniagent::router
