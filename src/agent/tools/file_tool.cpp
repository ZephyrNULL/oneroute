#include "agent/tools/file_tool.h"
#include "core/logging.h"
#include <nlohmann/json.hpp>
#include <fstream>
#include <sstream>
#include <filesystem>
#include <algorithm>

namespace omniagent::agent {

namespace fs = std::filesystem;

FileTool::FileTool(std::string_view workspace_dir) : workspace_(workspace_dir) {}

void FileTool::set_workspace(std::string_view dir) {
    workspace_ = std::string(dir);
}

bool FileTool::is_path_safe(std::string_view path) const {
    try {
        auto workspace_canonical = fs::canonical(workspace_);
        auto target = fs::canonical(workspace_ / fs::path(path));
        // Check target starts with workspace
        auto target_str = target.string();
        auto ws_str = workspace_canonical.string();
        if (target_str.size() < ws_str.size()) return false;
        if (target_str.compare(0, ws_str.size(), ws_str) != 0) return false;
        // Must be followed by / or be exact
        if (target_str.size() == ws_str.size()) return true;
        return target_str[ws_str.size()] == '/';
    } catch (...) {
        return false;
    }
}

ToolDefinition FileTool::definition() const {
    ToolDefinition def;
    def.name = "file_read";
    def.description = "Read a file from the workspace";
    def.parameters_json = R"({"type":"object","properties":{"path":{"type":"string"}},"required":["path"]})";
    def.dangerous = false;
    return def;
}

ToolResult FileTool::execute(const providers::ToolCall& call) {
    ToolResult result;
    result.name = call.name;
    result.tool_call_id = call.id;

    try {
        auto j = nlohmann::json::parse(call.arguments);
        std::string path = j.value("path", "");

        if (!is_path_safe(path)) {
            result.success = false;
            result.error = "Path outside workspace: " + path;
            return result;
        }

        auto full = workspace_ / fs::path(path);
        if (!fs::exists(full)) {
            result.success = false;
            result.error = "File not found: " + path;
            return result;
        }

        std::ifstream f(full, std::ios::binary);
        std::stringstream ss;
        ss << f.rdbuf();
        result.output = ss.str();
        result.success = true;
    } catch (const std::exception& e) {
        result.success = false;
        result.error = e.what();
    }
    return result;
}

} // namespace omniagent::agent
