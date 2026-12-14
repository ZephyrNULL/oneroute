#include "models_panel.h"
#include <imgui.h>

namespace omniagent::ui {

void ModelsPanel::render(bool* open) {
    if (!ImGui::Begin("Models Browser", open)) {
        ImGui::End();
        return;
    }
    ImGui::Text("Available models from registered providers");
    ImGui::Text("Filter: _________________");
    ImGui::End();
}

} // namespace omniagent::ui
