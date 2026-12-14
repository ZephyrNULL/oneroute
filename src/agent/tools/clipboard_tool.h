#pragma once

#include "agent/tool.h"
#include <string>

namespace omniagent::agent {

class ClipboardTool : public Tool {
public:
    ClipboardTool();
    ToolDefinition definition() const override;
    ToolResult execute(const providers::ToolCall& call) override;
};

} // namespace omniagent::agent
