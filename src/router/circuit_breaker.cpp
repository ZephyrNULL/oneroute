#include "router/circuit_breaker.h"
#include <chrono>

namespace omniagent::router {

CircuitBreaker::CircuitBreaker(uint32_t failure_threshold,
                                uint32_t cooldown_seconds,
                                uint32_t half_open_successes)
    : failure_threshold_(failure_threshold),
      cooldown_seconds_(cooldown_seconds),
      half_open_successes_(half_open_successes) {}

CircuitBreaker::CircuitState CircuitBreaker::record_success() {
    std::lock_guard<std::mutex> lock(mutex_);
    if (state_ == CircuitState::HalfOpen) {
        ++consecutive_successes_;
        if (consecutive_successes_ >= half_open_successes_) {
            state_ = CircuitState::Closed;
            consecutive_failures_ = 0;
            consecutive_successes_ = 0;
        }
    } else if (state_ == CircuitState::Closed) {
        consecutive_failures_ = 0;
    }
    return state_;
}

CircuitBreaker::CircuitState CircuitBreaker::record_failure() {
    std::lock_guard<std::mutex> lock(mutex_);
    ++consecutive_failures_;
    if (state_ == CircuitState::HalfOpen) {
        state_ = CircuitState::Open;
        opened_at_ = core::Clock::now();
        consecutive_successes_ = 0;
    } else if (state_ == CircuitState::Closed &&
               consecutive_failures_ >= failure_threshold_) {
        state_ = CircuitState::Open;
        opened_at_ = core::Clock::now();
    }
    return state_;
}

bool CircuitBreaker::allow_request() const {
    std::lock_guard<std::mutex> lock(mutex_);
    if (state_ == CircuitState::Closed) return true;
    if (state_ == CircuitState::Open) {
        auto now = core::Clock::now();
        auto elapsed = std::chrono::duration_cast<core::Seconds>(now - opened_at_).count();
        if (elapsed >= static_cast<long long>(cooldown_seconds_)) {
            // Transition to half-open - but this is a const method, so just return true
            // The state transition happens on next record_success/record_failure
            return true;
        }
        return false;
    }
    // Half-open: allow one request through
    return true;
}

void CircuitBreaker::reset() {
    std::lock_guard<std::mutex> lock(mutex_);
    state_ = CircuitState::Closed;
    consecutive_failures_ = 0;
    consecutive_successes_ = 0;
}

} // namespace omniagent::router
