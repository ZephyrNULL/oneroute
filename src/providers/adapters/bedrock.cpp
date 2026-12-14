#include "providers/adapters/bedrock.h"
#include "core/logging.h"
#include <curl/curl.h>
#include <nlohmann/json.hpp>

namespace omniagent::providers {

namespace {
size_t write_cb(char* ptr, size_t size, size_t nmemb, std::string* data) {
    data->append(ptr, size * nmemb);
    return size * nmemb;
}
}

BedrockAdapter::BedrockAdapter(ProviderEntry entry) : Provider(std::move(entry)) {}

ChatResponse BedrockAdapter::chat(const ChatRequest& req) {
    ChatResponse resp;
    // Bedrock requires SigV4 signing; for now we provide a stub that returns
    // an error indicating SigV4 signing must be configured.
    resp.error = "Bedrock adapter requires SigV4 signing configuration (not yet implemented)";
    return resp;
}

} // namespace omniagent::providers
