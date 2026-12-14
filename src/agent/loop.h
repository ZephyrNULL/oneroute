#pragma once

#include "core/types.h"
#include "providers/provider.h"
#include "router/router.h"
#include <string>
#include <vector>
#include <map>
#include <functional>
#include <atomic>
#include <mutex>

namespace omniagent::agent {

struct ToolResult {
    std::string tool_call_id;
    std::string name;
    std::string output;        // plaintext result
    std::string error;
    bool success = true;
};

struct AgentStep {
    int step_number;
    std::string reasoning;     // model's plan/reasoning
    std::vector<providers::ToolCall> tool_calls;
    std::vector<ToolResult> tool_results;
    std::string response;
};

class AgentLoop {
public:
    using ToolHandler = std::function<ToolResult(const providers::ToolCall&)>;

    AgentLoop(std::shared_ptr<router::Router> router);

    // Register a tool handler by name.
    void register_tool(std::string_view name, ToolHandler handler);

    // Run the agent loop: plan → tool → observe → reflect → respond.
    // Returns the final response and the trace of steps.
    std::string run(std::string_view user_input,
                    const std::vector<providers::ChatMessage>& system_messages,
                    const std::vector<providers::ToolCall>& available_tools,
                    uint32_t max_steps,
                    std::atomic<bool>& stop_flag,
                    std::vector<AgentStep>& trace_out);

    void set_sensitive(bool sensitive) { sensitive_ = sensitive; }

private:
    std::shared_ptr<router::Router> router_;
    std::map<std::string, ToolHandler> tools_;
    bool sensitive_ = false;
    std::mutex trace_mutex_;
};

} // namespace omniagent::agent
