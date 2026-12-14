#include "providers/adapters/azure.h"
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

AzureAdapter::AzureAdapter(ProviderEntry entry) : Provider(std::move(entry)) {}

ChatResponse AzureAdapter::chat(const ChatRequest& req) {
    ChatResponse resp;
    // Azure OpenAI uses OpenAI-compatible format with resource-specific URL
    std::string url = entry_.base_url;
    if (!url.empty() && url.back() == '/') url.pop_back();
    url += "/openai/deployments/" + req.model + "/chat/completions?api-version=2024-02-01";

    nlohmann::json j;
    j["model"] = req.model;
    nlohmann::json messages = nlohmann::json::array();
    for (auto& m : req.messages) {
        nlohmann::json msg;
        msg["role"] = m.role;
        msg["content"] = m.content;
        messages.push_back(msg);
    }
    j["messages"] = messages;
    j["temperature"] = req.temperature;
    j["stream"] = false;

    CURL* curl = curl_easy_init();
    if (!curl) { resp.error = "failed to initialize curl"; return resp; }

    struct curl_slist* headers = nullptr;
    headers = curl_slist_append(headers, "Content-Type: application/json");
    headers = curl_slist_append(headers, "api-key: REDACTED");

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
            if (jr.contains("choices") && !jr["choices"].empty()) {
                resp.content = jr["choices"][0].value("message", nlohmann::json::object()).value("content", "");
                resp.model = req.model;
            }
        } catch (...) {
            resp.error = "parse error";
        }
    }

    curl_slist_free_all(headers);
    curl_easy_cleanup(curl);
    return resp;
}

} // namespace omniagent::providers
