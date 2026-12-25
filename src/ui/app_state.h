#pragma once

#include "core/types.h"
#include "providers/provider.h"
#include <mutex>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace omniagent::ui {

struct SessionUsage {
    uint64_t requests = 0;
    uint64_t failed_requests = 0;
    uint64_t tokens_in = 0;
    uint64_t tokens_out = 0;
    double estimated_cost_usd = 0.0;
    std::vector<double> latency_ms;
};

// Shared runtime state for the UI: provider catalog, active connection,
// chat client, session usage and activity log.
class AppState {
public:
    static AppState& instance();

    void initialize();

    std::vector<ProviderEntry> providers() const;
    const std::vector<std::string>& quick_connect_ids() const;
    std::optional<ProviderEntry> find_provider(std::string_view id) const;

    std::vector<std::string> models_for(std::string_view provider_id) const;
    std::string default_model_for(std::string_view provider_id) const;
    bool requires_api_key(std::string_view provider_id) const;

    bool connect(std::string_view provider_id,
                 std::string_view model,
                 std::string_view api_key,
                 std::string& error);
    void disconnect();
    bool select_model(std::string_view model, std::string& error);

    bool is_connected() const;
    const std::string& connected_provider_id() const;
    const std::string& connected_provider_name() const;
    const std::string& connected_model() const;

    providers::ChatResponse send_chat(const std::vector<providers::ChatMessage>& messages);

    bool add_custom_provider(std::string display_name,
                             std::string base_url,
                             std::string api_format,
                             std::string model,
                             std::string api_key,
                             std::string& error);

    SessionUsage usage() const;
    std::vector<std::string> activity_log() const;
    void record_activity(std::string message);

private:
    AppState() = default;
    void append_activity(std::string message);

    mutable std::mutex mutex_;
    std::vector<ProviderEntry> providers_;
    std::vector<std::string> quick_ids_;
    std::string connected_id_;
    std::string connected_name_;
    std::string connected_model_;
    std::string api_key_;
    std::string key_ref_;
    SessionUsage usage_;
    std::vector<std::string> activity_;
};

} // namespace omniagent::ui
