#pragma once

#include "providers/provider.h"
#include <string>

namespace omniagent::providers {

class GeminiAdapter : public Provider {
public:
    GeminiAdapter(ProviderEntry entry);
    ChatResponse chat(const ChatRequest& req) override;
private:
    std::string build_url(const std::string& model) const;
    std::string translate_request(const ChatRequest& req) const;
    ChatResponse parse_response(std::string_view body) const;
};

} // namespace omniagent::providers
