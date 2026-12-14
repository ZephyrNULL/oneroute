#pragma once

#include "providers/provider.h"
#include <string>

namespace omniagent::providers {

class AnthropicAdapter : public Provider {
public:
    AnthropicAdapter(ProviderEntry entry);
    ChatResponse chat(const ChatRequest& req) override;
private:
    std::string build_url(std::string_view path) const;
    std::string translate_request(const ChatRequest& req) const;
    ChatResponse parse_response(std::string_view body) const;
};

} // namespace omniagent::providers
