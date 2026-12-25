#include <catch2/catch_all.hpp>
#include <router/failover.h>
#include <router/strategy.h>
#include <router/key_rotation.h>
#include <router/health_tracker.h>
#include <providers/provider.h>
#include <string>
#include <vector>

using namespace omniagent;
using namespace omniagent::router;
using namespace omniagent::providers;

// A fake adapter that fails then succeeds
class TestAdapter : public Provider {
public:
    TestAdapter(ProviderEntry entry, bool fail_first, FailureType fail_type)
        : Provider(std::move(entry)), fail_first_(fail_first), fail_type_(fail_type) {}
    ChatResponse chat(const ChatRequest&) override {
        if (fail_first_) {
            fail_first_ = false;
            ChatResponse r;
            r.error = "simulated error";
            return r;
        }
        ChatResponse r;
        r.content = "success";
        r.model = "test-model";
        r.finished = true;
        return r;
    }
private:
    bool fail_first_;
    FailureType fail_type_;
};

TEST_CASE("Failover succeeds on second provider", "[failover]") {
    RoutingConfig config;
    config.max_failover_hops = 5;
    std::shared_ptr<Strategy> strategy(make_strategy("priority"));
    auto key_rot = std::make_shared<KeyRotation>();
    auto health = std::make_shared<HealthTracker>();

    auto factory = [](const ProviderEntry& entry) {
        return std::make_unique<TestAdapter>(entry, true, FailureType::Http5xx);
    };

    FailoverEngine engine(config, strategy, key_rot, health, factory);

    ProviderEntry p1;
    p1.id = "provider-a";
    p1.display_name = "Provider A";
    p1.base_url = "https://a.example.com";
    p1.allow_failover_target = true;

    ProviderEntry p2;
    p2.id = "provider-b";
    p2.display_name = "Provider B";
    p2.base_url = "https://b.example.com";
    p2.allow_failover_target = true;

    ChatRequest req;
    req.model = "test-model";
    req.messages = {{"user", "hi", "", ""}};

    auto resp = engine.execute(req, {p1, p2}, false);
    REQUIRE(resp.error.empty());
    REQUIRE(resp.content == "success");
    REQUIRE(engine.last_attempts().size() == 2); // first fails, second succeeds
}

TEST_CASE("Failover exhausts all providers", "[failover]") {
    RoutingConfig config;
    config.max_failover_hops = 5;
    std::shared_ptr<Strategy> strategy(make_strategy("priority"));
    auto key_rot = std::make_shared<KeyRotation>();
    auto health = std::make_shared<HealthTracker>();

    auto factory = [](const ProviderEntry& entry) {
        return std::make_unique<TestAdapter>(entry, true, FailureType::Http5xx);
    };

    FailoverEngine engine(config, strategy, key_rot, health, factory);

    ProviderEntry p1;
    p1.id = "provider-a";
    p1.display_name = "Provider A";
    p1.base_url = "https://a.example.com";
    p1.allow_failover_target = true;

    ChatRequest req;
    req.model = "test-model";
    req.messages = {{"user", "hi", "", ""}};

    auto resp = engine.execute(req, {p1}, false);
    REQUIRE(!resp.error.empty());
    REQUIRE(resp.error.find("exhausted") != std::string::npos);
}

TEST_CASE("Sensitive conversation restricted to allowed providers", "[failover]") {
    RoutingConfig config;
    config.max_failover_hops = 5;
    std::shared_ptr<Strategy> strategy(make_strategy("priority"));
    auto key_rot = std::make_shared<KeyRotation>();
    auto health = std::make_shared<HealthTracker>();

    auto factory = [](const ProviderEntry& entry) {
        return std::make_unique<TestAdapter>(entry, false, FailureType::Unknown);
    };

    FailoverEngine engine(config, strategy, key_rot, health, factory);

    // Trusted provider that succeeds
    ProviderEntry trusted;
    trusted.id = "trusted-provider";
    trusted.display_name = "Trusted";
    trusted.base_url = "https://trusted.example.com";
    trusted.data_sensitivity = DataSensitivity::Trusted;
    trusted.allow_failover_target = true;

    // Untrusted provider
    ProviderEntry untrusted;
    untrusted.id = "untrusted-provider";
    untrusted.display_name = "Untrusted";
    untrusted.base_url = "https://untrusted.example.com";
    untrusted.data_sensitivity = DataSensitivity::Any;
    untrusted.allow_failover_target = true;

    ChatRequest req;
    req.model = "test-model";
    req.messages = {{"user", "secret", "", ""}};

    auto resp = engine.execute(req, {trusted, untrusted}, true);
    REQUIRE(resp.error.empty());
    REQUIRE(resp.content == "success");
    // Only the trusted provider should have been attempted
    bool attempted_untrusted = false;
    for (auto& a : engine.last_attempts()) {
        if (a.provider_id == "untrusted-provider") attempted_untrusted = true;
    }
    REQUIRE(attempted_untrusted == false);
}
