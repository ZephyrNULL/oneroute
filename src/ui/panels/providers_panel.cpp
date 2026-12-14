#include "providers_panel.h"
#include "providers/registry.h"
#include <imgui.h>

namespace omniagent::ui {

void ProvidersPanel::render(bool* open) {
    if (!ImGui::Begin("Providers", open)) {
        ImGui::End();
        return;
    }

    ImGui::Text("Provider Registry (%d providers)", (int)providers_.size());

    if (ImGui::BeginTable("providers_table", 4,
                          ImGuiTableFlags_RowBg | ImGuiTableFlags_Borders |
                          ImGuiTableFlags_Resizable | ImGuiTableFlags_ScrollY,
                          ImVec2(0, 200))) {
        ImGui::TableSetupColumn("ID");
        ImGui::TableSetupColumn("Name");
        ImGui::TableSetupColumn("Tier");
        ImGui::TableSetupColumn("Verified");
        ImGui::TableHeadersRow();

        for (size_t i = 0; i < providers_.size(); ++i) {
            auto& p = providers_[i];
            ImGui::TableNextRow();
            ImGui::TableSetColumnIndex(0);
            if (ImGui::Selectable(p.id.c_str(), selected_idx_ == (int)i,
                                  ImGuiSelectableFlags_SpanAllColumns)) {
                selected_idx_ = (int)i;
            }
            ImGui::TableSetColumnIndex(1);
            ImGui::Text("%s", p.display_name.c_str());
            ImGui::TableSetColumnIndex(2);
            const char* tier = "unknown";
            if (p.tier == omniagent::ProviderTier::Free) tier = "free";
            else if (p.tier == omniagent::ProviderTier::Paid) tier = "paid";
            else if (p.tier == omniagent::ProviderTier::Local) tier = "local";
            ImGui::Text("%s", tier);
            ImGui::TableSetColumnIndex(3);
            ImGui::Text("%s", p.verified ? "yes" : "no");
        }
        ImGui::EndTable();
    }

    ImGui::Separator();
    ImGui::Text("Add Custom Provider");
    ImGui::InputText("##new_url", &new_provider_url_, ImGuiInputTextFlags_CharsNoBlank);
    ImGui::SameLine();
    ImGui::InputText("##new_key", &new_provider_key_, ImGuiInputTextFlags_Password);
    ImGui::SameLine();
    if (ImGui::Button("Add")) {
        // TODO: add provider to registry
    }
    ImGui::SameLine();
    if (ImGui::Button("Test Failover")) {
        // TODO: simulate failover
    }

    ImGui::End();
}

} // namespace omniagent::ui
