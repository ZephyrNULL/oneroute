#include <catch2/catch_all.hpp>
#include <router/scoring.h>
#include <core/types.h>
#include <vector>

using namespace omniagent;
using namespace omniagent::router;

TEST_CASE("Scorer ranks candidates", "[scoring]") {
    RoutingConfig config;
    Scorer scorer(config);

    std::vector<Candidate> cands = {
        {"provider-a", "model-1", 0.0, 1.0},
        {"provider-b", "model-2", 0.0, 0.5},
    };

    HealthTracker tracker;
    auto result = scorer.score(cands, tracker);
    REQUIRE(result.size() == 2);
    REQUIRE(result[0].score >= result[1].score);
}
