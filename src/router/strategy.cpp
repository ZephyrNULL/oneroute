#include "router/strategy.h"
#include <algorithm>

namespace omniagent::router {

std::vector<RoutingCandidate> PriorityStrategy::select(
    const std::vector<providers::ProviderEntry>& providers,
    const std::string& current_provider) const {
    std::vector<RoutingCandidate> result;
    for (auto& p : providers) {
        result.push_back({p.id, p.id, 1.0});
    }
    // Priority order = order in the list
    return result;
}

std::vector<RoutingCandidate> RoundRobinStrategy::select(
    const std::vector<providers::ProviderEntry>& providers,
    const std::string& current_provider) const {
    std::vector<RoutingCandidate> result;
    for (auto& p : providers) {
        result.push_back({p.id, p.id, 1.0});
    }
    if (result.empty()) return result;
    // Rotate starting point
    size_t start = index_ % result.size();
    index_++;
    std::rotate(result.begin(), result.begin() + start, result.end());
    return result;
}

std::vector<RoutingCandidate> LowestCostStrategy::select(
    const std::vector<providers::ProviderEntry>& providers,
    const std::string& current_provider) const {
    std::vector<RoutingCandidate> result;
    for (auto& p : providers) {
        double weight = (p.tier == providers::ProviderTier::Free) ? 1.0 : 0.5;
        result.push_back({p.id, p.id, weight});
    }
    std::sort(result.begin(), result.end(),
              [](const RoutingCandidate& a, const RoutingCandidate& b) {
                  return a.weight > b.weight;
              });
    return result;
}

std::vector<RoutingCandidate> FreeFirstStrategy::select(
    const std::vector<providers::ProviderEntry>& providers,
    const std::string& current_provider) const {
    std::vector<RoutingCandidate> free, paid;
    for (auto& p : providers) {
        RoutingCandidate c{p.id, p.id, 1.0};
        if (p.tier == providers::ProviderTier::Free || p.tier == providers::ProviderTier::Local)
            free.push_back(c);
        else
            paid.push_back(c);
    }
    free.insert(free.end(), paid.begin(), paid.end());
    return free;
}

std::unique_ptr<Strategy> make_strategy(const std::string& name) {
    if (name == "priority") return std::make_unique<PriorityStrategy>();
    if (name == "round_robin") return std::make_unique<RoundRobinStrategy>();
    if (name == "lowest_cost") return std::make_unique<LowestCostStrategy>();
    if (name == "free_first") return std::make_unique<FreeFirstStrategy>();
    return std::make_unique<PriorityStrategy>();
}

} // namespace omniagent::router
