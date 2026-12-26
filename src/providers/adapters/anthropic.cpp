#include "providers/adapters/anthropic.h"
#include "core/logging.h"
#include "core/redaction.h"
#include <curl/curl.h>
#include <nlohmann/json.hpp>
#include <sstream>

namespace omniagent::providers {

namespace {
size_t write_cb(char* ptr, size_t size, size_t nmemb, std::string* data) {
    data->append(ptr, size * nmemb);
    return size * nmemb;
}
}

AnthropicAdapter::AnthropicAdapter(ProviderEntry entry) : Provider(std::move(entry)) {}

std::string AnthropicAdapter::build_url(std::string_view path) const {
    std::string url = entry_.base_url;
    if (!url.empty() && url.back() == '/') url.pop_back();
    url += path;
    return url;
}

std::string AnthropicAdapter::translate_request(const ChatRequest& req) const {
    nlohmann::json j;
    j["model"] = req.model;
    j["max_tokens"] = req.max_tokens > 0 ? req.max_tokens : 1024;
    j["temperature"] = req.temperature;
    j["top_p"] = req.top_p;
    j["stream"] = req.stream;
    nlohmann::json messages = nlohmann::json::array();
    std::string system;
    for (auto& m : req.messages) {
        if (m.role == "system") {
            system = m.content;
            continue;
        }
        nlohmann::json msg;
        msg["role"] = (m.role == "assistant") ? "assistant" : "user";
        msg["content"] = m.content;
        messages.push_back(msg);
    }
    if (!system.empty()) j["system"] = system;
    j["messages"] = messages;
    return j.dump();
}

ChatResponse AnthropicAdapter::parse_response(std::string_view body) const {
    ChatResponse resp;
    try {
        auto j = nlohmann::json::parse(body);
        if (j.contains("error")) {
            resp.error = j["error"].value("message", "provider error");
            return resp;
        }
        resp.model = j.value("model", "");
        if (j.contains("content") && j["content"].is_array()) {
            for (auto& block : j["content"]) {
                if (block.value("type", "") == "text") {
                    resp.content += block.value("text", "");
                }
            }
        }
        resp.finished = j.value("stop_reason", "") != "";
        if (j.contains("usage")) {
            resp.tokens_in = j["usage"].value("input_tokens", 0u);
            resp.tokens_out = j["usage"].value("output_tokens", 0u);
        }
    } catch (const std::exception& e) {
        resp.error = "parse error: " + std::string(e.what());
    }
    return resp;
}

ChatResponse AnthropicAdapter::chat(const ChatRequest& req) {
    ChatResponse resp;
    std::string url = build_url("/v1/messages");
    std::string body = translate_request(req);

    CURL* curl = curl_easy_init();
    if (!curl) { resp.error = "failed to initialize curl"; return resp; }

    struct curl_slist* headers = nullptr;
    headers = curl_slist_append(headers, "Content-Type: application/json");
    headers = curl_slist_append(headers, "anthropic-version: 2023-06-01");
    if (!api_key_.empty()) {
        std::string auth = "x-api-key: " + api_key_;
        headers = curl_slist_append(headers, auth.c_str());
    }

    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_POST, 1L);
    curl_easy_setopt(curl, CURLOPT_POSTFIELDS, body.c_str());
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_cb);
    std::string response;
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT_MS, 30000);
    curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER, 1L);
    curl_easy_setopt(curl, CURLOPT_SSL_VERIFYHOST, 2L);

    CURLcode res = curl_easy_perform(curl);
    long http_code = 0;
    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &http_code);

    if (res != CURLE_OK) {
        resp.error = "transport error: " + std::string(curl_easy_strerror(res));
    } else if (http_code >= 400) {
        resp.error = "HTTP " + std::to_string(http_code) + ": " + core::redact(response);
    } else {
        resp = parse_response(response);
    }

    curl_slist_free_all(headers);
    curl_easy_cleanup(curl);
    return resp;
}

} // namespace omniagent::providers
