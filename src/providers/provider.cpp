#include "providers/provider.h"

namespace omniagent::providers {

Provider::Provider(ProviderEntry entry) : entry_(std::move(entry)) {}

double Provider::estimate_cost(uint64_t tokens_in, uint64_t tokens_out) const {
    auto it = entry_.models.find(entry_.id); // not used; find by model
    (void)it;
    double cost = 0.0;
    // Use default model pricing if available
    for (auto& [_, mi] : entry_.models) {
        cost += (mi.input_price_per_1k * tokens_in + mi.output_price_per_1k * tokens_out) / 1000.0;
        break; // use first model
    }
    return cost;
}

} // namespace omniagent::providers
