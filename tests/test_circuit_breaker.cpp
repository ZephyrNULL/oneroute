#include <catch2/catch_all.hpp>
#include <router/circuit_breaker.h>

using namespace omniagent::router;

TEST_CASE("Circuit breaker: closed initially", "[circuit]") {
    CircuitBreaker cb(3, 30, 2);
    REQUIRE(cb.state() == CircuitState::Closed);
    REQUIRE(cb.allow_request() == true);
}

TEST_CASE("Circuit breaker: opens after failures", "[circuit]") {
    CircuitBreaker cb(3, 30, 2);
    REQUIRE(cb.allow_request() == true);
    cb.record_failure();
    cb.record_failure();
    REQUIRE(cb.state() == CircuitState::Closed);
    cb.record_failure();
    REQUIRE(cb.state() == CircuitState::Open);
    REQUIRE(cb.allow_request() == false);
}

TEST_CASE("Circuit breaker: half-open recovery", "[circuit]") {
    CircuitBreaker cb(3, 0, 2); // cooldown 0 for test
    cb.record_failure(); cb.record_failure(); cb.record_failure();
    REQUIRE(cb.state() == CircuitState::Open);
    // After cooldown (0 seconds), allow_request returns true (half-open)
    REQUIRE(cb.allow_request() == true);
    cb.record_success();
    REQUIRE(cb.state() == CircuitState::HalfOpen);
    cb.record_success();
    REQUIRE(cb.state() == CircuitState::Closed);
}
