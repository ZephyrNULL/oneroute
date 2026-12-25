#pragma once

#include "core/types.h"
#include "agent/loop.h"
#include "providers/provider.h"
#include <string>
#include <vector>
#include <map>
#include <memory>
#include <functional>

namespace omniagent::agent {

struct ToolDefinition {
    std::string name;
    std::string description;
    std::string parameters_json; // JSON schema
    bool dangerous = false;      // requires explicit user approval
};

class Tool {
public:
    virtual ~Tool() = default;
    virtual ToolDefinition definition() const = 0;
    virtual ToolResult execute(const providers::ToolCall& call) = 0;
};

using ToolPtr = std::shared_ptr<Tool>;

} // namespace omniagent::agent
