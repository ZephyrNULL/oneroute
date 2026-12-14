#pragma once

#include "providers/provider.h"
#include <string>

namespace omniagent::providers {

class CohereAdapter : public Provider {
public:
    CohereAdapter(ProviderEntry entry);
    ChatResponse chat(const ChatRequest& req) override;
};

} // namespace omniagent::providers
