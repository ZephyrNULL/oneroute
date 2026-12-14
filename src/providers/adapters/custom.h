#pragma once

#include "providers/provider.h"
#include <string>

namespace omniagent::providers {

class CustomAdapter : public Provider {
public:
    CustomAdapter(ProviderEntry entry);
    ChatResponse chat(const ChatRequest& req) override;
};

} // namespace omniagent::providers
