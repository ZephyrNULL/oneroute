#include "core/config.h"
#include <fstream>
#include <sstream>

namespace omniagent::core {

Config& Config::instance() {
    static Config inst;
    return inst;
}

bool Config::load(const std::string& path) {
    std::ifstream f(path);
    if (!f.is_open()) return false;
    std::stringstream ss;
    ss << f.rdbuf();
    try {
        auto j = nlohmann::json::parse(ss.str());
        return load_json(j);
    } catch (...) {
        return false;
    }
}

bool Config::load_json(const nlohmann::json& j) {
    std::lock_guard<std::mutex> lock(mutex_);
    if (j.contains("routing")) {
        auto& r = j["routing"];
        if (r.contains("strategy")) routing_.strategy = r["strategy"].get<std::string>();
        if (r.contains("max_failover_hops")) routing_.max_failover_hops = r["max_failover_hops"].get<uint32_t>();
        if (r.contains("total_request_deadline_seconds"))
            routing_.total_request_deadline_seconds = r["total_request_deadline_seconds"].get<uint32_t>();
        if (r.contains("backoff")) {
            auto& b = r["backoff"];
            if (b.contains("base_ms")) routing_.backoff.base_ms = b["base_ms"].get<uint32_t>();
            if (b.contains("max_ms")) routing_.backoff.max_ms = b["max_ms"].get<uint32_t>();
            if (b.contains("jitter_ms")) routing_.backoff.jitter_ms = b["jitter_ms"].get<uint32_t>();
        }
        if (r.contains("circuit_breaker")) {
            auto& cb = r["circuit_breaker"];
            if (cb.contains("failure_threshold")) routing_.circuit_breaker.failure_threshold = cb["failure_threshold"].get<uint32_t>();
            if (cb.contains("cooldown_seconds")) routing_.circuit_breaker.cooldown_seconds = cb["cooldown_seconds"].get<uint32_t>();
            if (cb.contains("half_open_successes")) routing_.circuit_breaker.half_open_successes = cb["half_open_successes"].get<uint32_t>();
        }
        if (r.contains("scoring_weights")) {
            auto& w = r["scoring_weights"];
            if (w.contains("health")) routing_.scoring_weights.health = w["health"].get<double>();
            if (w.contains("success_rate")) routing_.scoring_weights.success_rate = w["success_rate"].get<double>();
            if (w.contains("latency_p95")) routing_.scoring_weights.latency_p95 = w["latency_p95"].get<double>();
            if (w.contains("free_quota")) routing_.scoring_weights.free_quota = w["free_quota"].get<double>();
            if (w.contains("cost")) routing_.scoring_weights.cost = w["cost"].get<double>();
            if (w.contains("user_priority")) routing_.scoring_weights.user_priority = w["user_priority"].get<double>();
        }
        if (r.contains("retry_content_refusals")) routing_.retry_content_refusals = r["retry_content_refusals"].get<bool>();
        if (r.contains("failover_allow_untrusted")) routing_.failover_allow_untrusted = r["failover_allow_untrusted"].get<bool>();
        if (r.contains("failover_allow_list")) routing_.failover_allow_list = r["failover_allow_list"].get<std::vector<std::string>>();
        if (r.contains("failover_local_only")) routing_.failover_local_only = r["failover_local_only"].get<bool>();
    }
    if (j.contains("data_dir")) data_dir_ = j["data_dir"].get<std::string>();
    if (j.contains("http_timeout_ms")) http_timeout_ms_ = j["http_timeout_ms"].get<uint32_t>();
    if (j.contains("gateway_enabled")) gateway_enabled_ = j["gateway_enabled"].get<bool>();
    if (j.contains("gateway_port")) gateway_port_ = j["gateway_port"].get<uint16_t>();
    if (j.contains("gateway_api_key")) gateway_api_key_ = j["gateway_api_key"].get<std::string>();
    if (j.contains("failover_warning_shown")) failover_warning_shown_ = j["failover_warning_shown"].get<bool>();
    if (j.contains("sensitive_mode")) sensitive_mode_ = j["sensitive_mode"].get<bool>();
    return true;
}

nlohmann::json Config::to_json() const {
    std::lock_guard<std::mutex> lock(mutex_);
    nlohmann::json j;
    j["routing"]["strategy"] = routing_.strategy;
    j["routing"]["max_failover_hops"] = routing_.max_failover_hops;
    j["routing"]["total_request_deadline_seconds"] = routing_.total_request_deadline_seconds;
    j["routing"]["backoff"]["base_ms"] = routing_.backoff.base_ms;
    j["routing"]["backoff"]["max_ms"] = routing_.backoff.max_ms;
    j["routing"]["backoff"]["jitter_ms"] = routing_.backoff.jitter_ms;
    j["routing"]["circuit_breaker"]["failure_threshold"] = routing_.circuit_breaker.failure_threshold;
    j["routing"]["circuit_breaker"]["cooldown_seconds"] = routing_.circuit_breaker.cooldown_seconds;
    j["routing"]["circuit_breaker"]["half_open_successes"] = routing_.circuit_breaker.half_open_successes;
    j["routing"]["scoring_weights"]["health"] = routing_.scoring_weights.health;
    j["routing"]["scoring_weights"]["success_rate"] = routing_.scoring_weights.success_rate;
    j["routing"]["scoring_weights"]["latency_p95"] = routing_.scoring_weights.latency_p95;
    j["routing"]["scoring_weights"]["free_quota"] = routing_.scoring_weights.free_quota;
    j["routing"]["scoring_weights"]["cost"] = routing_.scoring_weights.cost;
    j["routing"]["scoring_weights"]["user_priority"] = routing_.scoring_weights.user_priority;
    j["routing"]["retry_content_refusals"] = routing_.retry_content_refusals;
    j["routing"]["failover_allow_untrusted"] = routing_.failover_allow_untrusted;
    j["routing"]["failover_allow_list"] = routing_.failover_allow_list;
    j["routing"]["failover_local_only"] = routing_.failover_local_only;
    j["data_dir"] = data_dir_;
    j["http_timeout_ms"] = http_timeout_ms_;
    j["gateway_enabled"] = gateway_enabled_;
    j["gateway_port"] = gateway_port_;
    j["failover_warning_shown"] = failover_warning_shown_;
    j["sensitive_mode"] = sensitive_mode_;
    return j;
}

void Config::set_routing(RoutingConfig cfg) {
    std::lock_guard<std::mutex> lock(mutex_);
    routing_ = std::move(cfg);
}

} // namespace omniagent::core
