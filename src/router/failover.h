#pragma once

#include "core/types.h"
#include "providers/provider.h"
#include "router/strategy.h"
#include "router/circuit_breaker.h"
#include "router/scoring.h"
#include "router/key_rotation.h"
#include "router/health_tracker.h"
#include <string>
#include <vector>
#include <map>
#include <memory>
#include <optional>
#include <functional>

namespace omniagent::providers { class Provider; }

namespace omniagent::router {

// Adapter factory function type: creates a Provider for a given entry.
using AdapterFactory = std::function<std::unique_ptr<providers::Provider>(
    const ProviderEntry&)>;

// Classification of a provider failure for failover decisions.
enum class FailureType {
    Timeout,
    ConnectionReset,
    Http408,
    Http400,
    Http401,
    Http403,
    Http429,
    Http402,
    Http404,
    Http5xx,
    DnsError,
    TlsError,
    MalformedResponse,
    EmptyResponse,
    ContentRefusal,
    Unknown
};

// A single failover attempt record for observability.
struct FailoverAttempt {
    std::string provider_id;
    std::string model;
    std::string key_alias; // never the actual key
    FailureType failure_type = FailureType::Unknown;
    std::string error_message;
    double latency_ms = 0.0;
    bool success = false;
};

class FailoverEngine {
public:
    FailoverEngine(const RoutingConfig& config,
                   std::shared_ptr<Strategy> strategy,
                   std::shared_ptr<KeyRotation> key_rotation,
                   std::shared_ptr<HealthTracker> health,
                   AdapterFactory adapter_factory);

    // Execute a chat request with automatic failover.
    providers::ChatResponse execute(const providers::ChatRequest& req,
                         const std::vector<ProviderEntry>& eligible_providers,
                         bool sensitive = false);

    const std::vector<FailoverAttempt>& last_attempts() const { return attempts_; }

private:
    FailureType classify_failure(long http_code, std::string_view error) const;
    bool should_failover_immediately(FailureType type) const;
    bool should_retry_same_key(FailureType type) const;
    bool should_rotate_key(FailureType type) const;
    bool is_privacy_allowed(const ProviderEntry& p, bool sensitive) const;

    RoutingConfig config_;
    std::shared_ptr<Strategy> strategy_;
    std::shared_ptr<KeyRotation> key_rotation_;
    std::shared_ptr<HealthTracker> health_;
    Scorer scorer_;
    AdapterFactory adapter_factory_;
    std::vector<FailoverAttempt> attempts_;
    mutable std::map<std::string, CircuitBreaker> provider_breakers_;
};

} // namespace omniagent::router
