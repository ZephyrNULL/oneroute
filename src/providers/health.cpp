#include "providers/health.h"
#include "core/logging.h"
#include <sstream>
#include <nlohmann/json.hpp>
#include <curl/curl.h>

namespace omniagent::providers {

namespace {

size_t write_cb(char* ptr, size_t size, size_t nmemb, std::string* data) {
    data->append(ptr, size * nmemb);
    return size * nmemb;
}

} // anonymous namespace

int HealthChecker::probe(std::string_view base_url,
                          std::string_view models_endpoint,
                          int timeout_ms) {
    CURL* curl = curl_easy_init();
    if (!curl) return -1;
    std::string url = std::string(base_url) + std::string(models_endpoint);
    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_TIMEOUT_MS, timeout_ms);
    curl_easy_setopt(curl, CURLOPT_NOBODY, 1L); // HEAD request
    curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);
    curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER, 1L);
    curl_easy_setopt(curl, CURLOPT_SSL_VERIFYHOST, 2L);

    long http_code = 0;
    CURLcode res = curl_easy_perform(curl);
    if (res == CURLE_OK) {
        curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &http_code);
    } else {
        core::Logging::logger()->warn("Health probe failed for {}: {}", url, curl_easy_strerror(res));
        http_code = -1;
    }
    curl_easy_cleanup(curl);
    return static_cast<int>(http_code);
}

std::vector<std::string> HealthChecker::fetch_models(std::string_view base_url,
                                                      std::string_view models_endpoint,
                                                      std::string_view bearer_token,
                                                      int timeout_ms) {
    std::vector<std::string> models;
    CURL* curl = curl_easy_init();
    if (!curl) return models;
    std::string url = std::string(base_url) + std::string(models_endpoint);
    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_TIMEOUT_MS, timeout_ms);
    curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);
    curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER, 1L);
    curl_easy_setopt(curl, CURLOPT_SSL_VERIFYHOST, 2L);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_cb);
    std::string response;
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);

    if (!bearer_token.empty()) {
        std::string auth = "Authorization: Bearer " + std::string(bearer_token);
        struct curl_slist* headers = nullptr;
        headers = curl_slist_append(headers, auth.c_str());
        curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
    }

    CURLcode res = curl_easy_perform(curl);
    if (res == CURLE_OK) {
        try {
            auto j = nlohmann::json::parse(response);
            if (j.contains("data") && j["data"].is_array()) {
                for (auto& item : j["data"]) {
                    if (item.contains("id")) models.push_back(item["id"].get<std::string>());
                }
            }
        } catch (...) {
            core::Logging::logger()->warn("Failed to parse model list from {}", url);
        }
    } else {
        core::Logging::logger()->warn("Failed to fetch models from {}: {}", url, curl_easy_strerror(res));
    }
    curl_easy_cleanup(curl);
    return models;
}

} // namespace omniagent::providers
