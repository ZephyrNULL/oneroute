#include "tools_panel.h"
#include <imgui.h>

namespace omniagent::ui {

void ToolsPanel::render(bool* open) {
    if (!ImGui::Begin("Tools & MCP", open)) {
        ImGui::End();
        return;
    }
    ImGui::Text("Built-in tools: file, shell, http, calc, clipboard");
    ImGui::Text("MCP client: stdio transport");
    ImGui::End();
}

} // namespace omniagent::ui
