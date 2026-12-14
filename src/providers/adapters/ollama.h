#pragma once

#include "providers/provider.h"
#include <string>

namespace omniagent::providers {

class OllamaAdapter : public Provider {
public:
    OllamaAdapter(ProviderEntry entry);
    ChatResponse chat(const ChatRequest& req) override;
};

} // namespace omniagent::providers
