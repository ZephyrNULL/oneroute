#pragma once

#include "core/types.h"
#include <string>
#include <vector>
#include <map>
#include <memory>
#include <mutex>

namespace omniagent::providers {

struct ChatMessage {
    std::string role;      // system, user, assistant, tool
    std::string content;
    std::string name;      // for tool calls
    std::string tool_call_id;
};

struct ToolCall {
    std::string id;
    std::string name;
    std::string arguments; // JSON string
};

struct ChatRequest {
    std::string model;
    std::vector<ChatMessage> messages;
    double temperature = 0.7;
    double top_p = 1.0;
    uint32_t max_tokens = 0;
    bool stream = false;
    std::vector<ToolCall> tools;       // tool definitions (JSON schema strings)
    bool json_mode = false;
    uint32_t context_window = 4096;
};

struct ChatResponse {
    std::string model;
    std::string content;
    std::vector<ToolCall> tool_calls;
    bool finished = false;
    uint64_t tokens_in = 0;
    uint64_t tokens_out = 0;
    std::string error;
};

class Provider {
public:
    Provider(ProviderEntry entry);
    virtual ~Provider() = default;

    const ProviderEntry& entry() const { return entry_; }

    // API key supplied by the caller (never read from config or logged).
    void set_api_key(std::string key) { api_key_ = std::move(key); }
    const std::string& api_key() const { return api_key_; }

    // Execute a chat completion. Derived classes implement the protocol-specific logic.
    virtual ChatResponse chat(const ChatRequest& req) = 0;

    // Check if provider supports a capability
    bool supports(Capability cap) const {
        return (entry_.capabilities & cap) == cap;
    }

    // Estimate cost for a request/response for a given model
    double estimate_cost(std::string_view model, uint64_t tokens_in, uint64_t tokens_out) const;

protected:
    ProviderEntry entry_;
    std::string api_key_;
};

} // namespace omniagent::providers
