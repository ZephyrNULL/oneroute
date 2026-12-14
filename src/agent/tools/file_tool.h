#pragma once

#include "agent/tool.h"
#include <string>

namespace omniagent::agent {

// Sandboxed file read/write tool. All paths are canonicalized and checked
// to be within the configured workspace directory.
class FileTool : public Tool {
public:
    explicit FileTool(std::string_view workspace_dir);
    ToolDefinition definition() const override;
    ToolResult execute(const providers::ToolCall& call) override;

    void set_workspace(std::string_view dir);
    std::string workspace() const { return workspace_; }

private:
    std::string workspace_;
    bool is_path_safe(std::string_view path) const;
};

} // namespace omniagent::agent
