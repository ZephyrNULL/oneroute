#pragma once

#include "providers/provider.h"
#include <string>

namespace omniagent::providers {

class OpenAICompatibleAdapter : public Provider {
public:
    OpenAICompatibleAdapter(ProviderEntry entry);
    ChatResponse chat(const ChatRequest& req) override;

private:
    std::string build_url(std::string_view path) const;
    std::string translate_request(const ChatRequest& req) const;
    ChatResponse parse_response(std::string_view body) const;
};

} // namespace omniagent::providers
