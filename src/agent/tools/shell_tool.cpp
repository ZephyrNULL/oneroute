#include "agent/tools/shell_tool.h"
#include "core/logging.h"
#include <nlohmann/json.hpp>
#include <cstdlib>
#include <cstdio>
#include <array>
#include <memory>
#include <sstream>

namespace omniagent::agent {

ShellTool::ShellTool() {}

ToolDefinition ShellTool::definition() const {
    ToolDefinition def;
    def.name = "shell_exec";
    def.description = "Execute a shell command (requires user approval)";
    def.parameters_json = R"({"type":"object","properties":{"command":{"type":"string"}},"required":["command"]})";
    def.dangerous = true;
    return def;
}

ToolResult ShellTool::execute(const providers::ToolCall& call) {
    ToolResult result;
    result.name = call.name;
    result.tool_call_id = call.id;

    try {
        auto j = nlohmann::json::parse(call.arguments);
        std::string command = j.value("command", "");

        // Extract first word as command name for allow/deny check
        size_t sp = command.find(' ');
        std::string cmd_name = (sp == std::string::npos) ? command : command.substr(0, sp);

        if (!allow_list_.empty() && allow_list_.find(cmd_name) == allow_list_.end()) {
            result.success = false;
            result.error = "Command not in allow-list: " + cmd_name;
            return result;
        }
        if (deny_list_.find(cmd_name) != deny_list_.end()) {
            result.success = false;
            result.error = "Command in deny-list: " + cmd_name;
            return result;
        }

        // Execute with popen (capture output)
        std::array<char, 4096> buffer;
        std::string output;
        std::string full_cmd = command + " 2>&1";
#ifdef _WIN32
        std::unique_ptr<FILE, decltype(&_pclose)> pipe(_popen(full_cmd.c_str(), "r"), _pclose);
#else
        std::unique_ptr<FILE, decltype(&pclose)> pipe(popen(full_cmd.c_str(), "r"), pclose);
#endif
        if (!pipe) {
            result.success = false;
            result.error = "Failed to execute command";
            return result;
        }
        while (fgets(buffer.data(), static_cast<int>(buffer.size()), pipe.get()) != nullptr) {
            output += buffer.data();
            if (output.size() > output_cap_) {
                output = output.substr(0, output_cap_) + "\n[output truncated]";
                break;
            }
        }

        result.output = output;
        result.success = true;
    } catch (const std::exception& e) {
        result.success = false;
        result.error = e.what();
    }
    return result;
}

void ShellTool::set_allow_list(std::set<std::string> cmds) { allow_list_ = std::move(cmds); }
void ShellTool::set_deny_list(std::set<std::string> cmds) { deny_list_ = std::move(cmds); }
void ShellTool::set_timeout_ms(uint32_t ms) { timeout_ms_ = ms; }
void ShellTool::set_output_cap(size_t bytes) { output_cap_ = bytes; }

} // namespace omniagent::agent
