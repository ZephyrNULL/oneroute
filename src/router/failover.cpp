#include "router/failover.h"
#include "providers/registry.h"
#include "core/logging.h"
#include "core/redaction.h"
#include <chrono>
#include <thread>
#include <random>
#include <algorithm>

namespace omniagent::router {

FailoverEngine::FailoverEngine(const RoutingConfig& config,
                                std::shared_ptr<Strategy> strategy,
                                std::shared_ptr<KeyRotation> key_rotation,
                                std::shared_ptr<HealthTracker> health,
                                AdapterFactory adapter_factory)
    : config_(config),
      strategy_(std::move(strategy)),
      key_rotation_(std::move(key_rotation)),
      health_(std::move(health)),
      scorer_(config),
      adapter_factory_(std::move(adapter_factory)) {}

FailureType FailoverEngine::classify_failure(long http_code,
                                              std::string_view error) const {
    std::string err = core::redact(error);
    std::transform(err.begin(), err.end(), err.begin(),
                   [](unsigned char c) { return std::tolower(c); });

    // Transport-level errors
    if (err.find("timeout") != std::string::npos ||
        err.find("timed out") != std::string::npos)
        return FailureType::Timeout;
    if (err.find("connection reset") != std::string::npos ||
        err.find("connection refused") != std::string::npos)
        return FailureType::ConnectionReset;
    if (err.find("dns") != std::string::npos || err.find("could not resolve") != std::string::npos)
        return FailureType::DnsError;
    if (err.find("tls") != std::string::npos || err.find("ssl") != std::string::npos ||
        err.find("certificate") != std::string::npos)
        return FailureType::TlsError;
    if (err.find("malformed") != std::string::npos ||
        err.find("parse error") != std::string::npos)
        return FailureType::MalformedResponse;
    if (err.find("empty") != std::string::npos)
        return FailureType::EmptyResponse;

    // HTTP status codes
    if (http_code == 408) return FailureType::Http408;
    if (http_code == 400) return FailureType::Http400;
    if (http_code == 401 || http_code == 403) return FailureType::Http401;
    if (http_code == 429) return FailureType::Http429;
    if (http_code == 402) return FailureType::Http402;
    if (http_code == 404) return FailureType::Http404;
    if (http_code >= 500 && http_code <= 599) return FailureType::Http5xx;

    return FailureType::Unknown;
}

bool FailoverEngine::should_failover_immediately(FailureType type) const {
    switch (type) {
        case FailureType::Http429:   // provider-wide rate limit
        case FailureType::Http402:   // quota exhausted
        case FailureType::Http404:   // model not found
        case FailureType::DnsError:
        case FailureType::TlsError:
        case FailureType::MalformedResponse:
        case FailureType::EmptyResponse:
        case FailureType::Http5xx:   // after retries exhausted
            return true;
        default:
            return false;
    }
}

bool FailoverEngine::should_retry_same_key(FailureType type) const {
    switch (type) {
        case FailureType::Timeout:
        case FailureType::ConnectionReset:
        case FailureType::Http408:
        case FailureType::Http5xx:
            return true;
        default:
            return false;
    }
}

bool FailoverEngine::should_rotate_key(FailureType type) const {
    switch (type) {
        case FailureType::Http401:
        case FailureType::Http403:
            return true;
        default:
            return false;
    }
}

bool FailoverEngine::is_privacy_allowed(const ProviderEntry& p,
                                         bool sensitive) const {
    if (sensitive) {
        // Sensitive conversations: only trusted or local providers, and must allow failover
        if (p.data_sensitivity == DataSensitivity::LocalOnly)
            return true;
        if (p.data_sensitivity == DataSensitivity::Trusted && p.allow_failover_target)
            return true;
        return false;
    }
    return p.allow_failover_target;
}

providers::ChatResponse FailoverEngine::execute(const providers::ChatRequest& req,
                                      const std::vector<ProviderEntry>& eligible_providers,
                                      bool sensitive) {
    providers::ChatResponse final_resp;
    attempts_.clear();

    auto start = Clock::now();
    auto deadline = start + Seconds(config_.total_request_deadline_seconds);

    // Build candidate list from strategy
    auto candidates = strategy_->select(eligible_providers);
    if (candidates.empty()) {
        final_resp.error = "No eligible providers";
        return final_resp;
    }

    // Filter by privacy controls
    std::vector<RoutingCandidate> filtered;
    for (auto& c : candidates) {
        auto entry = providers::Registry::instance().get(c.provider_id);
        if (!entry) continue;
        if (sensitive && !is_privacy_allowed(*entry, sensitive)) continue;
        filtered.push_back(c);
    }
    if (filtered.empty()) {
        final_resp.error = "No eligible providers satisfy privacy constraints";
        return final_resp;
    }

    // Score candidates
    auto scored = scorer_.score(
        [&filtered]() {
            std::vector<Candidate> cs;
            for (auto& f : filtered)
                cs.push_back(Candidate{f.provider_id, f.model, 0.0, f.weight});
            return cs;
        }(),
        *health_);

    uint32_t hops = 0;
    size_t candidate_idx = 0;

    while (candidate_idx < scored.size() && hops < config_.max_failover_hops) {
        auto now = Clock::now();
        if (now >= deadline) break;

        auto& cand = scored[candidate_idx];
        auto entry_opt = providers::Registry::instance().get(cand.provider_id);
        if (!entry_opt) { candidate_idx++; continue; }
        auto& entry = *entry_opt;

        // Check circuit breaker
        auto& breaker = provider_breakers_[cand.provider_id];
        if (!breaker.allow_request()) {
            candidate_idx++;
            continue;
        }

        // Get an API key
        std::string key_alias;
        if (key_rotation_) {
            auto key = key_rotation_->next_key(cand.provider_id);
            if (!key) { candidate_idx++; continue; }
            key_alias = key->alias;
        } else {
            key_alias = "default";
        }

        // Create adapter and attempt
        auto adapter = adapter_factory_(entry);
        if (!adapter) { candidate_idx++; continue; }

        auto attempt_start = Clock::now();
        providers::ChatResponse resp = adapter->chat(req);
        auto attempt_end = Clock::now();
        double latency_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
                                attempt_end - attempt_start).count();

        FailoverAttempt attempt;
        attempt.provider_id = cand.provider_id;
        attempt.model = cand.model;
        attempt.key_alias = key_alias;
        attempt.latency_ms = latency_ms;

        if (resp.error.empty()) {
            // Success
            attempt.success = true;
            attempts_.push_back(attempt);
            breaker.record_success();
            if (key_rotation_) key_rotation_->mark_success(cand.provider_id, key_alias);
            health_->record_request(cand.provider_id, latency_ms, true,
                                    resp.tokens_in, resp.tokens_out, 0.0);
            return resp;
        }

        // Failure
        attempt.success = false;
        attempt.failure_type = classify_failure(0, resp.error);
        attempt.error_message = core::redact(resp.error);
        attempts_.push_back(attempt);

        breaker.record_failure();
        if (key_rotation_) key_rotation_->mark_failure(cand.provider_id, key_alias);
        health_->record_request(cand.provider_id, latency_ms, false, 0, 0, 0.0);

        // Decide: retry same key, rotate key, or failover
        FailureType ft = attempt.failure_type;
        bool retried = false;

        if (should_retry_same_key(ft) && hops < 2) {
            // Retry once on same key with backoff
            uint32_t backoff_ms = config_.backoff.base_ms;
            std::this_thread::sleep_for(Milliseconds(backoff_ms));
            resp = adapter->chat(req);
            if (resp.error.empty()) {
                attempt.success = true;
                attempts_.back() = attempt;
                return resp;
            }
            retried = true;
        }

        if (should_rotate_key(ft) && key_rotation_) {
            // Try next key on same provider
            auto next_key = key_rotation_->next_key(cand.provider_id);
            if (next_key) {
                resp = adapter->chat(req);
                if (resp.error.empty()) {
                    attempt.success = true;
                    attempts_.back().key_alias = next_key->alias;
                    return resp;
                }
            }
        }

        if (should_failover_immediately(ft)) {
            // Move to next candidate
            candidate_idx++;
            hops++;
            continue;
        }

        // Unknown failure: try next provider
        candidate_idx++;
        hops++;
    }

    final_resp.error = "All providers exhausted after " + std::to_string(hops) + " hops";
    return final_resp;
}

} // namespace omniagent::router
