#include "providers/provider.h"

namespace omniagent::providers {

Provider::Provider(ProviderEntry entry) : entry_(std::move(entry)) {}

double Provider::estimate_cost(std::string_view model,
                                uint64_t tokens_in,
                                uint64_t tokens_out) const {
    double cost = 0.0;
    auto it = entry_.models.find(std::string(model));
    if (it != entry_.models.end()) {
        cost = (it->second.input_price_per_1k * tokens_in +
                it->second.output_price_per_1k * tokens_out) / 1000.0;
    } else if (!entry_.models.empty()) {
        // Fall back to first model's pricing
        const auto& mi = entry_.models.begin()->second;
        cost = (mi.input_price_per_1k * tokens_in +
                mi.output_price_per_1k * tokens_out) / 1000.0;
    }
    return cost;
}

} // namespace omniagent::providers
