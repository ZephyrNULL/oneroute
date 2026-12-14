#pragma once

#include "agent/tool.h"
#include <string>

namespace omniagent::agent {

class HttpTool : public Tool {
public:
    HttpTool();
    ToolDefinition definition() const override;
    ToolResult execute(const providers::ToolCall& call) override;
};

} // namespace omniagent::agent
