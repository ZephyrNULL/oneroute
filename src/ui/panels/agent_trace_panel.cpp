#include "agent_trace_panel.h"
#include <imgui.h>

namespace omniagent::ui {

void AgentTracePanel::render(bool* open) {
    if (!ImGui::Begin("Agent Trace", open)) {
        ImGui::End();
        return;
    }
    ImGui::Text("Agent execution trace (plan → tool → observe → reflect)");
    for (auto& step : trace_) {
        ImGui::Text("Step %d:", step.step_number);
        ImGui::TextWrapped("%s", step.reasoning.c_str());
        for (auto& tc : step.tool_calls) {
            ImGui::BulletText("Tool: %s (%s)", tc.name.c_str(), tc.id.c_str());
        }
        ImGui::Separator();
    }
    ImGui::End();
}

} // namespace omniagent::ui
