#include "settings_panel.h"
#include <imgui.h>

namespace omniagent::ui {

void SettingsPanel::render(bool* open) {
    if (!ImGui::Begin("Settings", open)) {
        ImGui::End();
        return;
    }
    ImGui::Text("Application Settings");
    ImGui::Checkbox("Sensitive mode", &sensitive_);
    ImGui::SameLine();
    ImGui::TextDisabled("(failover restricted to trusted providers)");
    ImGui::Checkbox("Gateway enabled", &gateway_enabled_);
    ImGui::End();
}

} // namespace omniagent::ui
