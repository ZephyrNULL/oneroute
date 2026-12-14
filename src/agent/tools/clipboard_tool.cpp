#include "agent/tools/clipboard_tool.h"

namespace omniagent::agent {

ClipboardTool::ClipboardTool() {}

ToolDefinition ClipboardTool::definition() const {
    ToolDefinition def;
    def.name = "clipboard";
    def.description = "Read/write clipboard";
    def.parameters_json = R"({"type":"object","properties":{"text":{"type":"string"}},"required":[]})";
    def.dangerous = false;
    return def;
}

ToolResult ClipboardTool::execute(const providers::ToolCall& call) {
    ToolResult result;
    result.name = call.name;
    result.tool_call_id = call.id;
    result.output = "clipboard not implemented on this platform";
    result.success = true;
    return result;
}

} // namespace omniagent::agent
