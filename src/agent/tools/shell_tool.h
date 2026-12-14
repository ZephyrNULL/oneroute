#pragma once

#include "agent/tool.h"
#include <string>
#include <set>

namespace omniagent::agent {

// Shell execution tool with explicit approval, timeouts, output caps,
// and optional allow/deny lists.
class ShellTool : public Tool {
public:
    ShellTool();
    ToolDefinition definition() const override;
    ToolResult execute(const providers::ToolCall& call) override;

    void set_allow_list(std::set<std::string> cmds);
    void set_deny_list(std::set<std::string> cmds);
    void set_timeout_ms(uint32_t ms);
    void set_output_cap(size_t bytes);

private:
    std::set<std::string> allow_list_;
    std::set<std::string> deny_list_;
    uint32_t timeout_ms_ = 10000;
    size_t output_cap_ = 1048576; // 1 MB
};

} // namespace omniagent::agent
