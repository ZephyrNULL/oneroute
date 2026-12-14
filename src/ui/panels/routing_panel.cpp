#include "routing_panel.h"
#include <imgui.h>

namespace omniagent::ui {

void RoutingPanel::render(bool* open) {
    if (!ImGui::Begin("Routing & Combos", open)) {
        ImGui::End();
        return;
    }
    ImGui::Text("Routing strategy: priority / round_robin / lowest_cost / free_first");
    ImGui::Text("Max failover hops: 5");
    ImGui::Text("Total request deadline: 60s");
    ImGui::Text("Circuit breaker: threshold 5, cooldown 30s");
    ImGui::End();
}

} // namespace omniagent::ui
