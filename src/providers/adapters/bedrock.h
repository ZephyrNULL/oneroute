#pragma once

#include "providers/provider.h"
#include <string>

namespace omniagent::providers {

class BedrockAdapter : public Provider {
public:
    BedrockAdapter(ProviderEntry entry);
    ChatResponse chat(const ChatRequest& req) override;
};

} // namespace omniagent::providers
