#pragma once

#include "core/types.h"
#include <mutex>
#include <string>

namespace omniagent::router {

// Circuit breaker states: closed (normal), open (failing), half-open (testing recovery)
enum class CircuitState { Closed, Open, HalfOpen };

class CircuitBreaker {
public:
    CircuitBreaker() : CircuitBreaker(5, 30, 3) {}
    CircuitBreaker(uint32_t failure_threshold,
                   uint32_t cooldown_seconds,
                   uint32_t half_open_successes);

    // Record a success. Returns new state.
    CircuitState record_success();

    // Record a failure. Returns new state.
    CircuitState record_failure();

    // Can a request attempt go through?
    bool allow_request() const;

    CircuitState state() const { return state_; }
    uint32_t consecutive_failures() const { return consecutive_failures_; }

    void reset();

private:
    uint32_t failure_threshold_;
    uint32_t cooldown_seconds_;
    uint32_t half_open_successes_;
    CircuitState state_ = CircuitState::Closed;
    uint32_t consecutive_failures_ = 0;
    uint32_t consecutive_successes_ = 0;
    TimePoint opened_at_;
    mutable std::mutex mutex_;
};

} // namespace omniagent::router
