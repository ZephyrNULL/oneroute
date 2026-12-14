#include "logs_panel.h"
#include <imgui.h>

namespace omniagent::ui {

void LogsPanel::add_log(std::string_view msg) {
    logs_.push_back(std::string(msg));
    if (logs_.size() > 1000) logs_.erase(logs_.begin());
}

void LogsPanel::render(bool* open) {
    if (!ImGui::Begin("Logs", open)) {
        ImGui::End();
        return;
    }
    ImGui::BeginChild("logs", ImVec2(0, 0), true);
    for (auto& l : logs_) {
        ImGui::TextUnformatted(l.c_str());
    }
    ImGui::EndChild();
    ImGui::End();
}

} // namespace omniagent::ui
