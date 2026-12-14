#include "ui/main_window.h"
#include "ui/theme.h"
#include "ui/widgets/toasts.h"
#include "ui/widgets/command_palette.h"
#include <imgui.h>
#include <implot.h>

namespace omniagent::ui {

MainWindow::MainWindow() {}
MainWindow::~MainWindow() {}

void MainWindow::render() {
    // Dockspace
    ImGuiWindowFlags window_flags = ImGuiWindowFlags_MenuBar | ImGuiWindowFlags_NoDocking;
    ImGui::Begin("OmniAgent", nullptr, window_flags);

    ImGuiID dock_id = ImGui::GetID("MyDockSpace");
    ImGui::DockSpace(dock_id, ImVec2(0.0f, 0.0f), ImGuiDockNodeFlags_PassthruCentralNode);

    if (ImGui::BeginMenuBar()) {
        if (ImGui::BeginMenu("File")) {
            if (ImGui::MenuItem("Exit")) { /* close app */ }
            ImGui::EndMenu();
        }
        if (ImGui::BeginMenu("View")) {
            ImGui::MenuItem("Chat", nullptr, &open_chat_);
            ImGui::MenuItem("Providers", nullptr, &open_providers_);
            ImGui::MenuItem("Routing", nullptr, &open_routing_);
            ImGui::MenuItem("Models", nullptr, &open_models_);
            ImGui::MenuItem("Usage", nullptr, &open_usage_);
            ImGui::MenuItem("Tools", nullptr, &open_tools_);
            ImGui::MenuItem("Logs", nullptr, &open_logs_);
            ImGui::MenuItem("Settings", nullptr, &open_settings_);
            ImGui::MenuItem("Agent Trace", nullptr, &open_agent_trace_);
            ImGui::Separator();
            if (ImGui::MenuItem("Command Palette", "Ctrl+K")) {
                command_palette_.set_open(true);
            }
            ImGui::EndMenu();
        }
        if (ImGui::BeginMenu("Theme")) {
            if (ImGui::MenuItem("Dark")) Theme::apply(Theme::Type::Dark);
            if (ImGui::MenuItem("Light")) Theme::apply(Theme::Type::Light);
            ImGui::EndMenu();
        }
        ImGui::EndMenuBar();
    }

    command_palette_.check_shortcut();
    command_palette_.render();

    chat_panel_.render(&open_chat_);
    providers_panel_.render(&open_providers_);
    routing_panel_.render(&open_routing_);
    models_panel_.render(&open_models_);
    usage_panel_.render(&open_usage_);
    tools_panel_.render(&open_tools_);
    logs_panel_.render(&open_logs_);
    settings_panel_.render(&open_settings_);
    agent_trace_panel_.render(&open_agent_trace_);

    // Toasts (render last, on top)
    Toasts::instance().render();

    ImGui::End();
}

} // namespace omniagent::ui
