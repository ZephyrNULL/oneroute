#include "router/scoring.h"
#include <algorithm>
#include <cmath>

namespace omniagent::router {

Scorer::Scorer(const RoutingConfig& config) : config_(config) {}

std::vector<Candidate> Scorer::score(std::vector<Candidate> candidates,
                                      const HealthTracker& tracker) const {
    for (auto& c : candidates) {
        auto health = tracker.snapshot(c.provider_id);
        double success = tracker.success_rate(c.provider_id);
        double p95 = tracker.p95_latency(c.provider_id);

        // Normalize latency (lower is better; cap at 10s)
        double latency_score = 1.0 - std::min(p95 / 10000.0, 1.0);

        // Health score: 1.0 if healthy, lower if circuit open or many failures
        double health_score = health.circuit_open ? 0.0 : 1.0;
        if (health.consecutive_failures > 0) {
            health_score *= std::exp(-0.5 * health.consecutive_failures);
        }

        // Cost score: lower cost is better (simple inverse)
        double cost_score = 1.0; // placeholder - would use actual pricing

        // Free quota score
        double quota_score = 1.0; // placeholder

        c.score = config_.scoring_weights.health * health_score +
                  config_.scoring_weights.success_rate * success +
                  config_.scoring_weights.latency_p95 * latency_score +
                  config_.scoring_weights.free_quota * quota_score +
                  config_.scoring_weights.cost * cost_score +
                  config_.scoring_weights.user_priority * c.priority;
    }

    std::sort(candidates.begin(), candidates.end(),
              [](const Candidate& a, const Candidate& b) { return a.score > b.score; });
    return candidates;
}

} // namespace omniagent::router
