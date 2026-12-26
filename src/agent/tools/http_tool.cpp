#include "agent/tools/http_tool.h"
#include "core/logging.h"
#include <nlohmann/json.hpp>
#include <curl/curl.h>
#include <sstream>

namespace omniagent::agent {

namespace {
size_t write_cb(char* ptr, size_t size, size_t nmemb, std::string* data) {
    data->append(ptr, size * nmemb);
    return size * nmemb;
}
}

HttpTool::HttpTool() {}

ToolDefinition HttpTool::definition() const {
    ToolDefinition def;
    def.name = "http_fetch";
    def.description = "Fetch data from a URL";
    def.parameters_json = R"({"type":"object","properties":{"url":{"type":"string"}},"required":["url"]})";
    def.dangerous = false;
    return def;
}

ToolResult HttpTool::execute(const providers::ToolCall& call) {
    ToolResult result;
    result.name = call.name;
    result.tool_call_id = call.id;

    try {
        auto j = nlohmann::json::parse(call.arguments);
        std::string url = j.value("url", "");

        CURL* curl = curl_easy_init();
        if (!curl) { result.success = false; result.error = "curl init failed"; return result; }

        curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_cb);
        std::string response;
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);
        curl_easy_setopt(curl, CURLOPT_TIMEOUT_MS, 15000);
        curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER, 1L);
        curl_easy_setopt(curl, CURLOPT_SSL_VERIFYHOST, 2L);
        curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);

        CURLcode res = curl_easy_perform(curl);
        long http_code = 0;
        curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &http_code);
        curl_easy_cleanup(curl);

        if (res != CURLE_OK) {
            result.success = false;
            result.error = curl_easy_strerror(res);
        } else if (http_code >= 400) {
            result.success = false;
            result.error = "HTTP " + std::to_string(http_code);
        } else {
            result.output = response;
            result.success = true;
        }
    } catch (const std::exception& e) {
        result.success = false;
        result.error = e.what();
    }
    return result;
}

} // namespace omniagent::agent
