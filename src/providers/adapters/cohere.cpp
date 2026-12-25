#include "providers/adapters/cohere.h"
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

CohereAdapter::CohereAdapter(ProviderEntry entry) : Provider(std::move(entry)) {}

ChatResponse CohereAdapter::chat(const ChatRequest& req) {
    ChatResponse resp;
    std::string url = entry_.base_url;
    if (!url.empty() && url.back() == '/') url.pop_back();
    url += "/v1/chat";

    nlohmann::json j;
    j["message"] = "";
    for (auto& m : req.messages) {
        if (m.role == "user") j["message"] = m.content;
        else if (m.role == "system") j["preamble"] = m.content;
    }
    j["model"] = req.model;
    j["temperature"] = req.temperature;
    j["stream"] = req.stream;

    CURL* curl = curl_easy_init();
    if (!curl) { resp.error = "failed to initialize curl"; return resp; }

    struct curl_slist* headers = nullptr;
    headers = curl_slist_append(headers, "Content-Type: application/json");
    if (!api_key_.empty()) {
        std::string auth = "Authorization: Bearer " + api_key_;
        headers = curl_slist_append(headers, auth.c_str());
    }

    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_POST, 1L);
    curl_easy_setopt(curl, CURLOPT_POSTFIELDS, j.dump().c_str());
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
        try {
            auto jr = nlohmann::json::parse(response);
            resp.content = jr.value("text", "");
            resp.model = req.model;
        } catch (...) {
            resp.error = "parse error";
        }
    }

    curl_slist_free_all(headers);
    curl_easy_cleanup(curl);
    return resp;
}

} // namespace omniagent::providers

