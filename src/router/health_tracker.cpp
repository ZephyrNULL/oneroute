#include "router/health_tracker.h"
#include <algorithm>
#include <numeric>

namespace omniagent::router {

void HealthTracker::record_request(std::string_view provider_id,
                                    double latency_ms,
                                    bool success,
                                    uint64_t tokens_in,
                                    uint64_t tokens_out,
                                    double cost_usd) {
    std::lock_guard<std::mutex> lock(mutex_);
    std::string pid(provider_id);
    auto& h = health_[pid];
    h.provider_id = pid;
    h.total_requests++;
    if (!success) h.total_failures++;
    else {
        h.total_tokens_in += tokens_in;
        h.total_tokens_out += tokens_out;
        h.estimated_cost_usd += cost_usd;
        h.last_success = core::Clock::now();
        h.consecutive_successes++;
        h.consecutive_failures = 0;
    }
    if (!success) {
        h.last_failure = core::Clock::now();
        h.consecutive_failures++;
        h.consecutive_successes = 0;
    }

    auto& lat = latencies_[pid];
    lat.push_back({latency_ms, success});
    if (lat.size() > kMaxLatencySamples) lat.pop_front();
}

ProviderHealth HealthTracker::snapshot(std::string_view provider_id) const {
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = health_.find(std::string(provider_id));
    if (it != health_.end()) return it->second;
    return ProviderHealth{std::string(provider_id)};
}

void HealthTracker::update_health(std::string_view provider_id, const ProviderHealth& h) {
    std::lock_guard<std::mutex> lock(mutex_);
    health_[std::string(provider_id)] = h;
}

double HealthTracker::p50_latency(std::string_view provider_id) const {
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = latencies_.find(std::string(provider_id));
    if (it == latencies_.end() || it->second.empty()) return 0.0;
    std::vector<double> samples;
    samples.reserve(it->second.size());
    for (auto& s : it->second) samples.push_back(s.ms);
    std::sort(samples.begin(), samples.end());
    size_t idx = samples.size() / 2;
    return samples[idx];
}

double HealthTracker::p95_latency(std::string_view provider_id) const {
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = latencies_.find(std::string(provider_id));
    if (it == latencies_.end() || it->second.empty()) return 0.0;
    std::vector<double> samples;
    samples.reserve(it->second.size());
    for (auto& s : it->second) samples.push_back(s.ms);
    std::sort(samples.begin(), samples.end());
    size_t idx = (size_t)(samples.size() * 0.95);
    if (idx >= samples.size()) idx = samples.size() - 1;
    return samples[idx];
}

double HealthTracker::success_rate(std::string_view provider_id) const {
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = health_.find(std::string(provider_id));
    if (it == health_.end() || it->second.total_requests == 0) return 1.0;
    return 1.0 - (double)it->second.total_failures / (double)it->second.total_requests;
}

} // namespace omniagent::router
