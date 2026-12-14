#pragma once

#include "agent/tool.h"
#include <string>
#include <vector>
#include <map>

namespace omniagent::agent {

// MCP (Model Context Protocol) client - stdio transport first.
class McpClient {
public:
    McpClient();
    ~McpClient();

    // Connect to an MCP server via stdio (launch command).
    bool connect(std::string_view command, std::vector<std::string> args);

    // List available tools from the MCP server.
    std::vector<ToolDefinition> list_tools();

    // Call a tool on the MCP server.
    ToolResult call_tool(std::string_view tool_name, std::string_view arguments);

    void disconnect();

private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};

} // namespace omniagent::agent
