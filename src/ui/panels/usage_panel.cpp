#include "usage_panel.h"
#include <imgui.h>
#include <implot.h>

namespace omniagent::ui {

void UsagePanel::render(bool* open) {
    if (!ImGui::Begin("Usage & Cost", open)) {
        ImGui::End();
        return;
    }
    ImGui::Text("Usage statistics and cost tracking");
    if (ImPlot::BeginPlot("##cost_plot", ImVec2(-1, 200))) {
        const float xs[] = { 0.0f };
        const float ys[] = { 0.0f };
        ImPlot::PlotLine("cost", xs, ys, 1);
        ImPlot::EndPlot();
    }
    ImGui::End();
}

} // namespace omniagent::ui
