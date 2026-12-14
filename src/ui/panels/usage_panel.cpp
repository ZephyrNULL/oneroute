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
        ImPlot::PlotLine("cost", nullptr, nullptr, 0);
        ImPlot::EndPlot();
    }
    ImGui::End();
}

} // namespace omniagent::ui
