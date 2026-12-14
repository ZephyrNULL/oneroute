#pragma once

#include "core/types.h"
#include <deque>
#include <map>
#include <string>
#include <mutex>

namespace omniagent::router {

class HealthTracker {
public:
    void record_request(std::string_view provider_id,
                        double latency_ms,
                        bool success,
                        uint64_t tokens_in,
                        uint64_t tokens_out,
                        double cost_usd);

    ProviderHealth snapshot(std::string_view provider_id) const;
    void update_health(std::string_view provider_id, const ProviderHealth& h);

    double p50_latency(std::string_view provider_id) const;
    double p95_latency(std::string_view provider_id) const;
    double success_rate(std::string_view provider_id) const;

private:
    struct LatencySample { double ms; bool success; };
    std::map<std::string, ProviderHealth> health_;
    std::map<std::string, std::deque<LatencySample>> latencies_;
    mutable std::mutex mutex_;
    static constexpr size_t kMaxLatencySamples = 1000;
};

} // namespace omniagent::router
