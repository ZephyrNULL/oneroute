#pragma once

#include "core/types.h"
#include "router/health_tracker.h"
#include <string>
#include <vector>

namespace omniagent::router {

struct Candidate {
    std::string provider_id;
    std::string model;
    double score = 0.0;
    double priority = 0.0;
};

class Scorer {
public:
    Scorer(const RoutingConfig& config);

    // Score candidates and return them sorted by score (highest first).
    std::vector<Candidate> score(std::vector<Candidate> candidates,
                                 const HealthTracker& tracker) const;

private:
    RoutingConfig config_;
};

} // namespace omniagent::router
