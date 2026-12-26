#pragma once

#include <imgui.h>
#include <memory>
#include <string>
#include "ui/panels/chat_panel.h"
#include "ui/panels/providers_panel.h"
#include "ui/panels/routing_panel.h"
#include "ui/panels/models_panel.h"
#include "ui/panels/usage_panel.h"
#include "ui/panels/tools_panel.h"
#include "ui/panels/logs_panel.h"
#include "ui/panels/settings_panel.h"
#include "ui/panels/agent_trace_panel.h"
#include "ui/widgets/command_palette.h"

namespace omniagent::ui {

class MainWindow {
public:
    MainWindow();
    ~MainWindow();

    void render();

private:
    bool show_demo_ = false;
    bool dock_initialized_ = false;

    ChatPanel chat_panel_;
    ProvidersPanel providers_panel_;
    RoutingPanel routing_panel_;
    ModelsPanel models_panel_;
    UsagePanel usage_panel_;
    ToolsPanel tools_panel_;
    LogsPanel logs_panel_;
    SettingsPanel settings_panel_;
    AgentTracePanel agent_trace_panel_;
    CommandPalette command_palette_;

    bool open_chat_ = true;
    bool open_providers_ = true;
    bool open_routing_ = false;
    bool open_models_ = false;
    bool open_usage_ = false;
    bool open_tools_ = false;
    bool open_logs_ = false;
    bool open_settings_ = false;
    bool open_agent_trace_ = false;
};

} // namespace omniagent::ui
