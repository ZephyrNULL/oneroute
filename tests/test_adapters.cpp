#include <catch2/catch_all.hpp>
#include <providers/adapters/openai_compatible.h>
#include <providers/adapters/anthropic.h>
#include <core/types.h>
#include <providers/provider.h>
#include <string>

using namespace omniagent;
using namespace omniagent::providers;

TEST_CASE("OpenAI-compatible adapter translates request", "[adapter]") {
    ProviderEntry entry;
    entry.id = "test";
    entry.display_name = "Test";
    entry.base_url = "https://api.example.com/v1";
    OpenAICompatibleAdapter adapter(entry);

    ChatRequest req;
    req.model = "gpt-4o";
    req.messages = {{"user", "Hello", "", ""}};
    req.temperature = 0.7;
    req.stream = false;

    std::string body = adapter.translate_request(req);
    REQUIRE(body.find("gpt-4o") != std::string::npos);
    REQUIRE(body.find("Hello") != std::string::npos);
}

TEST_CASE("Anthropic adapter translates request", "[adapter]") {
    ProviderEntry entry;
    entry.id = "anthropic-test";
    entry.display_name = "Anthropic Test";
    entry.base_url = "https://api.anthropic.com";
    AnthropicAdapter adapter(entry);

    ChatRequest req;
    req.model = "claude-3-5-sonnet";
    req.messages = {{"system", "You are helpful", "", ""}, {"user", "Hi", "", ""}};
    req.temperature = 0.7;
    req.stream = false;

    std::string body = adapter.translate_request(req);
    REQUIRE(body.find("claude-3-5-sonnet") != std::string::npos);
    REQUIRE(body.find("You are helpful") != std::string::npos);
    REQUIRE(body.find("Hi") != std::string::npos);
}
