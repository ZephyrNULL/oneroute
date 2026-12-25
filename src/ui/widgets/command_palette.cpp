#include "command_palette.h"
#include <imgui.h>
#include <imgui_stdlib.h>
#include <algorithm>

namespace omniagent::ui {

void CommandPalette::add_command(CommandPaletteItem cmd) {
    commands_.push_back(std::move(cmd));
}

void CommandPalette::check_shortcut() {
    ImGuiIO& io = ImGui::GetIO();
    if (io.KeyCtrl && ImGui::IsKeyPressed(ImGuiKey_K)) {
        open_ = true;
        filter_.clear();
        selected_idx_ = 0;
    }
}

void CommandPalette::render() {
    if (!open_) return;

    ImGui::SetNextWindowSize(ImVec2(600, 400), ImGuiCond_Appearing);
    if (!ImGui::Begin("Command Palette", &open_,
                      ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize |
                          ImGuiWindowFlags_AlwaysAutoResize)) {
        ImGui::End();
        return;
    }

    ImGui::Text("Commands (Ctrl+K)");
    ImGui::Separator();

    ImGui::PushItemWidth(-1);
    ImGui::InputText("##search", &filter_);
    ImGui::PopItemWidth();

    // Filter commands
    std::vector<size_t> matches;
    for (size_t i = 0; i < commands_.size(); ++i) {
        const auto& c = commands_[i];
        if (filter_.empty() ||
            c.label.find(filter_) != std::string::npos ||
            c.description.find(filter_) != std::string::npos) {
            matches.push_back(i);
        }
    }

    ImGui::BeginChild("palette_list", ImVec2(-1, 300), true);
    for (size_t i = 0; i < matches.size(); ++i) {
        const auto& c = commands_[matches[i]];
        bool selected = (selected_idx_ == static_cast<int>(i));
        ImGui::PushID(static_cast<int>(i));
        if (ImGui::Selectable(c.label.c_str(), selected,
                              ImGuiSelectableFlags_AllowDoubleClick)) {
            if (c.callback) c.callback();
            open_ = false;
        }
        if (selected) ImGui::SetItemDefaultFocus();
        ImGui::SameLine();
        ImGui::TextDisabled("%s", c.shortcut.c_str());
        ImGui::PopID();
    }
    ImGui::EndChild();

    if (!matches.empty() && ImGui::IsKeyPressed(ImGuiKey_Enter)) {
        if (commands_[matches[selected_idx_]].callback) {
            commands_[matches[selected_idx_]].callback();
        }
        open_ = false;
    }

    ImGui::End();
}

} // namespace omniagent::ui
