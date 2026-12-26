#include "providers/adapters/gemini.h"
#include "core/logging.h"
#include "core/redaction.h"
#include <curl/curl.h>
#include <nlohmann/json.hpp>

namespace omniagent::providers {

namespace {
size_t write_cb(char* ptr, size_t size, size_t nmemb, std::string* data) {
    data->append(ptr, size * nmemb);
    return size * nmemb;
}
}

GeminiAdapter::GeminiAdapter(ProviderEntry entry) : Provider(std::move(entry)) {}

std::string GeminiAdapter::build_url(const std::string& model) const {
    std::string url = entry_.base_url;
    if (!url.empty() && url.back() == '/') url.pop_back();
    url += "/v1beta/models/" + model + ":generateContent";
    return url;
}

std::string GeminiAdapter::translate_request(const ChatRequest& req) const {
    nlohmann::json j;
    nlohmann::json contents = nlohmann::json::array();
    std::string system;
    for (auto& m : req.messages) {
        if (m.role == "system") {
            system = m.content;
            continue;
        }
        nlohmann::json content;
        content["role"] = (m.role == "user") ? "user" : "model";
        nlohmann::json parts = nlohmann::json::array();
        parts.push_back({{"text", m.content}});
        content["parts"] = parts;
        contents.push_back(content);
    }
    j["contents"] = contents;
    if (!system.empty()) j["systemInstruction"] = {{"parts", {{{"text", system}}}}};
    nlohmann::json gen_cfg;
    gen_cfg["temperature"] = req.temperature;
    gen_cfg["topP"] = req.top_p;
    if (req.max_tokens > 0) gen_cfg["maxOutputTokens"] = req.max_tokens;
    j["generationConfig"] = gen_cfg;
    return j.dump();
}

ChatResponse GeminiAdapter::parse_response(std::string_view body) const {
    ChatResponse resp;
    try {
        auto j = nlohmann::json::parse(body);
        if (j.contains("error")) {
            resp.error = j["error"].value("message", "provider error");
            return resp;
        }
        if (j.contains("candidates") && j["candidates"].is_array() && !j["candidates"].empty()) {
            auto& cand = j["candidates"][0];
            if (cand.contains("content") && cand["content"].contains("parts")) {
                for (auto& part : cand["content"]["parts"]) {
                    resp.content += part.value("text", "");
                }
            }
            resp.finished = cand.value("finishReason", "") != "";
        }
    } catch (const std::exception& e) {
        resp.error = "parse error: " + std::string(e.what());
    }
    return resp;
}

ChatResponse GeminiAdapter::chat(const ChatRequest& req) {
    ChatResponse resp;
    std::string url = build_url(req.model);
    if (!api_key_.empty()) {
        CURL* escape_curl = curl_easy_init();
        if (escape_curl) {
            char* encoded = curl_easy_escape(escape_curl, api_key_.c_str(),
                                             static_cast<int>(api_key_.size()));
            if (encoded) {
                url += "?key=" + std::string(encoded);
                curl_free(encoded);
            }
            curl_easy_cleanup(escape_curl);
        }
    }
    std::string body = translate_request(req);

    CURL* curl = curl_easy_init();
    if (!curl) { resp.error = "failed to initialize curl"; return resp; }

    struct curl_slist* headers = nullptr;
    headers = curl_slist_append(headers, "Content-Type: application/json");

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
