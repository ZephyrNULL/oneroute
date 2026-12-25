#include "providers/adapters/openai_compatible.h"
#include "core/logging.h"
#include "core/redaction.h"
#include <curl/curl.h>
#include <sstream>
#include <nlohmann/json.hpp>

namespace omniagent::providers {

namespace {

size_t write_cb(char* ptr, size_t size, size_t nmemb, std::string* data) {
    data->append(ptr, size * nmemb);
    return size * nmemb;
}

} // anonymous namespace

OpenAICompatibleAdapter::OpenAICompatibleAdapter(ProviderEntry entry)
    : Provider(std::move(entry)) {}

std::string OpenAICompatibleAdapter::build_url(std::string_view path) const {
    std::string url = entry_.base_url;
    if (!url.empty() && url.back() == '/') url.pop_back();
    url += path;
    return url;
}

std::string OpenAICompatibleAdapter::translate_request(const ChatRequest& req) const {
    nlohmann::json j;
    j["model"] = req.model;
    nlohmann::json messages = nlohmann::json::array();
    for (auto& m : req.messages) {
        nlohmann::json msg;
        msg["role"] = m.role;
        msg["content"] = m.content;
        if (!m.name.empty()) msg["name"] = m.name;
        if (!m.tool_call_id.empty()) msg["tool_call_id"] = m.tool_call_id;
        messages.push_back(msg);
    }
    j["messages"] = messages;
    j["temperature"] = req.temperature;
    j["top_p"] = req.top_p;
    if (req.max_tokens > 0) j["max_tokens"] = req.max_tokens;
    j["stream"] = req.stream;
    if (req.json_mode) j["response_format"] = nlohmann::json{{"type", "json_object"}};
    return j.dump();
}

ChatResponse OpenAICompatibleAdapter::parse_response(std::string_view body) const {
    ChatResponse resp;
    try {
        auto j = nlohmann::json::parse(body);
        if (j.contains("error")) {
            resp.error = j["error"].value("message", "provider error");
            return resp;
        }
        if (j.contains("id")) resp.model = j.value("model", "");
        if (j.contains("choices") && j["choices"].is_array() && !j["choices"].empty()) {
            auto& choice = j["choices"][0];
            if (choice.contains("message")) {
                auto& msg = choice["message"];
                resp.content = msg.value("content", "");
                resp.finished = choice.value("finish_reason", "") != "";
                if (msg.contains("tool_calls") && msg["tool_calls"].is_array()) {
                    for (auto& tc : msg["tool_calls"]) {
                        ToolCall call;
                        call.id = tc.value("id", "");
                        call.name = tc.value("function", nlohmann::json::object()).value("name", "");
                        call.arguments = tc.value("function", nlohmann::json::object()).value("arguments", "{}");
                        resp.tool_calls.push_back(std::move(call));
                    }
                }
            }
        }
        if (j.contains("usage")) {
            resp.tokens_in = j["usage"].value("prompt_tokens", 0u);
            resp.tokens_out = j["usage"].value("completion_tokens", 0u);
        }
    } catch (const std::exception& e) {
        resp.error = "parse error: " + std::string(e.what());
    }
    return resp;
}

ChatResponse OpenAICompatibleAdapter::chat(const ChatRequest& req) {
    ChatResponse resp;
    std::string url = build_url("/chat/completions");
    std::string body = translate_request(req);

    CURL* curl = curl_easy_init();
    if (!curl) {
        resp.error = "failed to initialize curl";
        return resp;
    }

    struct curl_slist* headers = nullptr;
    headers = curl_slist_append(headers, "Content-Type: application/json");
    if (!api_key_.empty()) {
        std::string auth = "Authorization: Bearer " + api_key_;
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
    curl_easy_setopt(curl, CURLOPT_TCP_KEEPALIVE, 1L);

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
