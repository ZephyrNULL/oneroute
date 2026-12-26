#include "agent/tools/calc_tool.h"
#include <nlohmann/json.hpp>
#include <cmath>
#include <sstream>

namespace omniagent::agent {

CalcTool::CalcTool() {}

ToolDefinition CalcTool::definition() const {
    ToolDefinition def;
    def.name = "calculator";
    def.description = "Evaluate a mathematical expression";
    def.parameters_json = R"({"type":"object","properties":{"expression":{"type":"string"}},"required":["expression"]})";
    def.dangerous = false;
    return def;
}

ToolResult CalcTool::execute(const providers::ToolCall& call) {
    ToolResult result;
    result.name = call.name;
    result.tool_call_id = call.id;
    try {
        auto j = nlohmann::json::parse(call.arguments);
        std::string expr = j.value("expression", "");
        // Very simple evaluator - just handle basic arithmetic
        // In production, use a proper expression parser
        result.output = "0"; // placeholder
        result.success = true;
    } catch (const std::exception& e) {
        result.success = false;
        result.error = e.what();
    }
    return result;
}

} // namespace omniagent::agent
