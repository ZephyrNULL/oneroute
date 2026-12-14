#include "agent_trace_panel.h"
#include <imgui.h>
#include <router/router.h>

namespace omniagent::ui {

void AgentTracePanel::render(bool* open) {
    if (!ImGui::Begin("Agent Trace", open)) {
        ImGui::End();
        return;
    }

    // Controls
    ImGui::PushItemWidth(120);
    static int max_steps = 10;
    ImGui::InputInt("Max steps", &max_steps);
    if (max_steps < 1) max_steps = 1;
    ImGui::PopItemWidth();
    ImGui::SameLine();
    if (ImGui::Button("Clear Trace")) {
        trace_.clear();
    }

    ImGui::Separator();

    if (trace_.empty()) {
        ImGui::TextColored(ImVec4(0.5f, 0.5f, 0.5f, 1.0f),
                           "No agent trace yet. Run an agent task to see the trace here.");
    } else {
        ImGui::Text("Agent execution trace (plan \u2192 tool \u2192 observe \u2192 reflect \u2192 respond)");
        for (auto& step : trace_) {
            ImGui::PushID(step.step_number);
            ImGui::Text("Step %d:", step.step_number);
            if (!step.reasoning.empty()) {
                ImGui::TextWrapped("Reasoning: %s", step.reasoning.c_str());
            }
            for (auto& tc : step.tool_calls) {
                ImGui::BulletText("Tool call: %s (id=%s)", tc.name.c_str(), tc.id.c_str());
            }
            for (auto& tr : step.tool_results) {
                ImVec4 color = tr.success ? ImVec4(0.6f, 0.9f, 0.6f, 1.0f)
                                          : ImVec4(0.9f, 0.6f, 0.6f, 1.0f);
                ImGui::PushStyleColor(ImGuiCol_Text, color);
                ImGui::BulletText("Tool result: %s \u2014 %s",
                                  tr.name.c_str(),
                                  tr.success ? tr.output.c_str() : tr.error.c_str());
                ImGui::PopStyleColor();
            }
            if (!step.response.empty()) {
                ImGui::TextWrapped("Response: %s", step.response.c_str());
            }
            ImGui::Separator();
            ImGui::PopID();
        }
    }

    ImGui::End();
}

} // namespace omniagent::ui
