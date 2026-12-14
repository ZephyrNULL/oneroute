#pragma once

#include "providers/provider.h"
#include <string>

namespace omniagent::providers {

class AzureAdapter : public Provider {
public:
    AzureAdapter(ProviderEntry entry);
    ChatResponse chat(const ChatRequest& req) override;
};

} // namespace omniagent::providers
