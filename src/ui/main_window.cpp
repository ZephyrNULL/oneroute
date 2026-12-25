#include "ui/main_window.h"
#include "ui/theme.h"
#include "ui/widgets/toasts.h"
#include "ui/widgets/command_palette.h"
#include <imgui.h>
#include <imgui_internal.h>
#include <implot.h>

namespace omniagent::ui {

MainWindow::MainWindow() {}
MainWindow::~MainWindow() {}

void MainWindow::render() {
    ImGuiViewport* viewport = ImGui::GetMainViewport();
    ImGui::SetNextWindowPos(viewport->Pos);
    ImGui::SetNextWindowSize(viewport->Size);
    ImGui::SetNextWindowViewport(viewport->ID);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
    ImGuiWindowFlags window_flags =
        ImGuiWindowFlags_MenuBar | ImGuiWindowFlags_NoDocking |
        ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoCollapse |
        ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove |
        ImGuiWindowFlags_NoBringToFrontOnFocus | ImGuiWindowFlags_NoNavFocus;
    ImGui::Begin("OmniAgent", nullptr, window_flags);
    ImGui::PopStyleVar(2);

    ImGuiID dock_id = ImGui::GetID("MyDockSpace");
    if (!dock_initialized_) {
        dock_initialized_ = true;
        ImGui::DockBuilderRemoveNode(dock_id);
        ImGui::DockBuilderAddNode(dock_id, ImGuiDockNodeFlags_DockSpace);
        ImGui::DockBuilderSetNodeSize(dock_id, viewport->Size);

        ImGuiID dock_main = dock_id;
        ImGuiID dock_left = ImGui::DockBuilderSplitNode(dock_main, ImGuiDir_Left, 0.22f, nullptr, &dock_main);
        ImGuiID dock_right = ImGui::DockBuilderSplitNode(dock_main, ImGuiDir_Right, 0.25f, nullptr, &dock_main);
        ImGuiID dock_bottom = ImGui::DockBuilderSplitNode(dock_main, ImGuiDir_Down, 0.25f, nullptr, &dock_main);

        ImGui::DockBuilderDockWindow("Providers", dock_left);
        ImGui::DockBuilderDockWindow("Routing & Combos", dock_left);
        ImGui::DockBuilderDockWindow("Models Browser", dock_left);
        ImGui::DockBuilderDockWindow("Settings", dock_left);

        ImGui::DockBuilderDockWindow("Chat", dock_main);
        ImGui::DockBuilderDockWindow("Logs", dock_bottom);
        ImGui::DockBuilderDockWindow("Usage & Cost", dock_bottom);
        ImGui::DockBuilderDockWindow("Tools & MCP", dock_bottom);

        ImGui::DockBuilderDockWindow("Agent Trace", dock_right);
        ImGui::DockBuilderFinish(dock_id);
    }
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
