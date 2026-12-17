#include "agent/loop.h"
#include "core/logging.h"
#include <sstream>

namespace omniagent::agent {

AgentLoop::AgentLoop(std::shared_ptr<router::Router> router)
    : router_(std::move(router)) {}

void AgentLoop::register_tool(std::string_view name, ToolHandler handler) {
    std::lock_guard<std::mutex> lock(trace_mutex_);
    tools_[std::string(name)] = std::move(handler);
}

std::string AgentLoop::run(std::string_view user_input,
                            const std::vector<providers::ChatMessage>& system_messages,
                            const std::vector<providers::ToolCall>& available_tools,
                            uint32_t max_steps,
                            std::atomic<bool>& stop_flag,
                            std::vector<AgentStep>& trace_out) {
    std::vector<providers::ChatMessage> messages = system_messages;
    messages.push_back({"user", std::string(user_input), "", "", ""});

    std::string final_response;

    for (uint32_t step = 0; step < max_steps && !stop_flag.load(); ++step) {
        AgentStep agent_step;
        agent_step.step_number = static_cast<int>(step) + 1;

        providers::ChatRequest req;
        req.model = ""; // router will select
        req.messages = messages;
        req.temperature = 0.7;
        req.stream = false;

        // Build tool definitions for the provider
        // For now, pass available tool names as context in the system message
        if (!available_tools.empty()) {
            std::string tools_desc = "Available tools: ";
            for (auto& t : available_tools) {
                tools_desc += t.name + "(" + t.arguments + "), ";
            }
            messages.push_back({"system", tools_desc, "", "", ""});
        }

        auto resp = router_->chat(req, {}, sensitive_);
        if (!resp.error.empty()) {
            core::Logging::logger()->error("Agent step {} failed: {}", step + 1, resp.error);
            final_response = "Error: " + resp.error;
            break;
        }

        agent_step.response = resp.content;
        agent_step.tool_calls = resp.tool_calls;

        if (!resp.tool_calls.empty()) {
            // Execute tool calls
            for (auto& tc : resp.tool_calls) {
                ToolResult result;
                result.tool_call_id = tc.id;
                result.name = tc.name;
                auto it = tools_.find(tc.name);
                if (it != tools_.end()) {
                    result = it->second(tc);
                } else {
                    result.success = false;
                    result.error = "Unknown tool: " + tc.name;
                }
                agent_step.tool_results.push_back(result);

                // Add tool result to messages
                providers::ChatMessage msg;
                msg.role = "tool";
                msg.content = result.success ? result.output : result.error;
                msg.tool_call_id = tc.id;
                messages.push_back(msg);
            }
            trace_out.push_back(std::move(agent_step));
            continue; // loop again to reflect on results
        }

        // No tool calls - this is the final response
        final_response = resp.content;
        trace_out.push_back(std::move(agent_step));
        break;
    }

    if (stop_flag.load()) {
        final_response = "Stopped by user.";
    }

    return final_response;
}

} // namespace omniagent::agent
