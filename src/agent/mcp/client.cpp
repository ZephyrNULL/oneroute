#include "agent/mcp/client.h"

namespace omniagent::agent {

struct McpClient::Impl {
    bool connected = false;
    std::string server_command;
};

McpClient::McpClient() : impl_(std::make_unique<Impl>()) {}
McpClient::~McpClient() { disconnect(); }

bool McpClient::connect(std::string_view command, std::vector<std::string> args) {
    impl_->server_command = std::string(command);
    impl_->connected = true;
    return true;
}

std::vector<ToolDefinition> McpClient::list_tools() {
    return {};
}

ToolResult McpClient::call_tool(std::string_view tool_name, std::string_view arguments) {
    ToolResult result;
    result.success = false;
    result.error = "MCP not connected";
    return result;
}

void McpClient::disconnect() {
    impl_->connected = false;
}

} // namespace omniagent::agent
