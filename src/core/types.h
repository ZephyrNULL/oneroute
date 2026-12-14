#pragma once

#include <string>
#include <string_view>
#include <vector>
#include <map>
#include <unordered_map>
#include <optional>
#include <variant>
#include <chrono>
#include <cstdint>
#include <memory>
#include <mutex>

namespace omniagent {

using String = std::string;
using StringView = std::string_view;
using Strings = std::vector<String>;
using StringMap = std::unordered_map<String, String>;

using Milliseconds = std::chrono::milliseconds;
using Seconds = std::chrono::seconds;
using Clock = std::chrono::steady_clock;
using TimePoint = Clock::time_point;

enum class ProviderTier { Free, Freemium, Paid, Local, Unknown };
enum class AuthType { Bearer, Header, Query, None, OAuth };
enum class ApiFormat { OpenAICompatible, Anthropic, Gemini, Cohere, Ollama, AzureOpenAI, Bedrock, Custom };
enum class Capability : uint32_t {
    None = 0,
    Chat = 1 << 0,
    Vision = 1 << 1,
    Tools = 1 << 2,
    Embeddings = 1 << 3,
    Streaming = 1 << 4,
    JsonMode = 1 << 5,
};
enum class DataSensitivity { LocalOnly, Trusted, Any };

inline Capability operator|(Capability a, Capability b) {
    return static_cast<Capability>(static_cast<uint32_t>(a) | static_cast<uint32_t>(b));
}
inline Capability operator&(Capability a, Capability b) {
    return static_cast<Capability>(static_cast<uint32_t>(a) & static_cast<uint32_t>(b));
}
inline Capability& operator|=(Capability& a, Capability b) { a = a | b; return a; }

struct ModelInfo {
    String id;
    String name;
    uint32_t context_window = 4096;
    Capability capabilities = Capability::None;
    double input_price_per_1k = 0.0;
    double output_price_per_1k = 0.0;
    bool verified = false;
};

struct ProviderEntry {
    String id;
    String display_name;
    String base_url;
    AuthType auth = AuthType::Bearer;
    ApiFormat format = ApiFormat::OpenAICompatible;
    Strings auth_headers;      // additional header name -> value (value may be secret ref)
    String query_param;
    Strings models_endpoint;   // e.g. ["/models"] or static list below
    Strings static_models;
    std::map<String, ModelInfo> models;
    ProviderTier tier = ProviderTier::Unknown;
    uint32_t rate_limit_rpm = 0;
    Capability capabilities = Capability::None;
    bool allow_failover_target = true;
    DataSensitivity data_sensitivity = DataSensitivity::Any;
    bool verified = false;
    bool local_only = false;   // Ollama/Ollama-like local runtime
};

struct AuthSecret {
    String provider_id;
    String key_alias;          // e.g. "default", "key-2"
    String secret_ref;         // opaque handle into secret store
    bool active = true;
};

struct RoutingConfig {
    String strategy = "priority";       // priority, round_robin, lowest_cost, lowest_latency, free_first, combo
    uint32_t max_failover_hops = 5;
    uint32_t total_request_deadline_seconds = 60;
    struct {
        uint32_t base_ms = 250;
        uint32_t max_ms = 8000;
        uint32_t jitter_ms = 300;
    } backoff;
    struct {
        uint32_t failure_threshold = 5;
        uint32_t cooldown_seconds = 30;
        uint32_t half_open_successes = 3;
    } circuit_breaker;
    struct {
        double health = 0.30;
        double success_rate = 0.25;
        double latency_p95 = 0.20;
        double free_quota = 0.10;
        double cost = 0.10;
        double user_priority = 0.05;
    } scoring_weights;
    bool retry_content_refusals = false;
    bool failover_allow_untrusted = false;
    Strings failover_allow_list;      // if non-empty, restrict failover to these provider ids
    bool failover_local_only = false;
    Strings combos;                   // combo chain names
};

struct ProviderHealth {
    String provider_id;
    uint32_t consecutive_failures = 0;
    uint32_t consecutive_successes = 0;
    TimePoint last_failure{};
    TimePoint last_success{};
    TimePoint cooldown_until{};
    bool circuit_open = false;
    uint32_t total_requests = 0;
    uint32_t total_failures = 0;
    double p50_latency_ms = 0.0;
    double p95_latency_ms = 0.0;
    uint64_t total_tokens_in = 0;
    uint64_t total_tokens_out = 0;
    double estimated_cost_usd = 0.0;
};

} // namespace omniagent
