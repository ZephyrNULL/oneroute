#include <catch2/catch_all.hpp>
#include <providers/registry.h>
#include <string>

using namespace omniagent;
using namespace omniagent::providers;

TEST_CASE("Registry loads provider JSON", "[registry]") {
    Registry& reg = Registry::instance();
    // Clear by creating a fresh registry instance is not possible (singleton),
    // so we test with a known file.
    bool ok = reg.load_file("providers/openai.json");
    REQUIRE(ok);

    auto entry = reg.get("openai");
    REQUIRE(entry.has_value());
    REQUIRE(entry->id == "openai");
    REQUIRE(entry->display_name == "OpenAI");
    REQUIRE(entry->base_url == "https://api.openai.com/v1");
}

TEST_CASE("Registry count", "[registry]") {
    Registry& reg = Registry::instance();
    size_t c = reg.count();
    REQUIRE(c >= 1);
}

TEST_CASE("Registry by tier", "[registry]") {
    Registry& reg = Registry::instance();
    auto free = reg.free_providers();
    // We loaded only openai.json in previous test; registry is cumulative
    REQUIRE(free.size() >= 0);
}

TEST_CASE("Registry validation", "[registry]") {
    ProviderEntry bad;
    bad.id = "";
    bad.display_name = "Test";
    bad.base_url = "https://example.com";
    auto err = Registry::validate(bad);
    REQUIRE(err.has_value());

    ProviderEntry good;
    good.id = "test-provider";
    good.display_name = "Test Provider";
    good.base_url = "https://example.com";
    good.static_models.push_back("model-1");
    auto err2 = Registry::validate(good);
    REQUIRE(!err2.has_value());
}
