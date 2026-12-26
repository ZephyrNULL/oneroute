#include "providers_panel.h"
#include "ui/app_state.h"
#include "ui/widgets/toasts.h"
#include "core/types.h"
#include <imgui.h>
#include <imgui_stdlib.h>
#include <algorithm>

namespace omniagent::ui {

void ProvidersPanel::render(bool* open) {
    if (!ImGui::Begin("Providers", open)) {
        ImGui::End();
        return;
    }

    auto& state = AppState::instance();

    // --- Provider selection ---
    ImGui::Text("Provider");
    auto quick_ids = state.quick_connect_ids();
    std::vector<std::string> quick_names;
    int quick_idx = -1;
    for (size_t i = 0; i < quick_ids.size(); ++i) {
        auto entry = state.find_provider(quick_ids[i]);
        std::string label = entry ? entry->display_name : quick_ids[i];
        quick_names.push_back(label);
        if (quick_ids[i] == selected_provider_) quick_idx = static_cast<int>(i);
    }

    if (ImGui::BeginCombo("##provider_combo", quick_idx >= 0 ? quick_names[quick_idx].c_str() : "Choose provider...")) {
        for (size_t i = 0; i < quick_ids.size(); ++i) {
            bool sel = (quick_idx == static_cast<int>(i));
            if (ImGui::Selectable(quick_names[i].c_str(), sel)) {
                selected_provider_ = quick_ids[i];
                selected_model_ = state.default_model_for(selected_provider_);
                error_msg_.clear();
            }
            if (sel) ImGui::SetItemDefaultFocus();
        }
        ImGui::EndCombo();
    }
    ImGui::SameLine();
    ImGui::Checkbox("All", &show_all_);

    if (show_all_) {
        auto all = state.providers();
        ImGui::PushItemWidth(-1);
        ImGui::InputTextWithHint("##provider_filter", "Filter providers by name or ID...", &filter_);
        ImGui::PopItemWidth();
        if (ImGui::BeginChild("provider_browser", ImVec2(0, 150), true)) {
            int shown = 0;
            for (const auto& p : all) {
                if (!filter_.empty()) {
                    std::string hay = p.display_name + " " + p.id;
                    std::string f = filter_;
                    std::transform(f.begin(), f.end(), f.begin(),
                                   [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
                    std::transform(hay.begin(), hay.end(), hay.begin(),
                                   [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
                    if (hay.find(f) == std::string::npos) continue;
                }
                if (++shown > 150) break;
                std::string label = p.display_name + "  (" + p.id + ")";
                if (ImGui::Selectable(label.c_str(), p.id == selected_provider_)) {
                    selected_provider_ = p.id;
                    selected_model_ = state.default_model_for(selected_provider_);
                    error_msg_.clear();
                }
            }
            if (shown == 0) ImGui::TextDisabled("No providers match.");
        }
        ImGui::EndChild();
    }

    if (quick_idx < 0 && !show_all_) {
        ImGui::TextDisabled("Selected: %s", selected_provider_.c_str());
    }

    // --- API key ---
    bool needs_key = state.requires_api_key(selected_provider_);
    ImGui::Spacing();
    ImGui::Text("API key");
    if (needs_key) {
        ImGui::PushItemWidth(-1);
        if (focus_key_) {
            ImGui::SetKeyboardFocusHere();
            focus_key_ = false;
        }
        ImGui::InputTextWithHint("##api_key", "Paste your provider API key...",
                                 &api_key_, ImGuiInputTextFlags_Password);
        ImGui::PopItemWidth();
        ImGui::TextDisabled("Stored encrypted on this PC; never shown in logs.");
        // Connect button appears after API key input when not connected
        if (!state.is_connected()) {
            ImGui::SameLine();
            ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.16f, 0.47f, 0.82f, 1.0f));
            ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.22f, 0.56f, 0.95f, 1.0f));
            ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.12f, 0.38f, 0.70f, 1.0f));
            if (ImGui::Button("Connect", ImVec2(60, 28))) {
                // Connect with current provider and model, using the API key entered
                std::string error;
                if (state.connect(selected_provider_, selected_model_, api_key_, error)) {
                    Toasts::instance().add("Connected", ImVec4(0.45f, 0.95f, 0.60f, 1.0f));
                } else {
                    error_msg_ = error;
                }
            }
            ImGui::PopStyleColor(3);
        }
    } else {
        ImGui::TextDisabled("Not needed — this provider runs locally.");
    }

    // --- Model ---
    ImGui::Spacing();
    ImGui::Text("Model");
    auto models = state.models_for(selected_provider_);
    if (!models.empty()) {
        if (selected_model_.empty() ||
            std::find(models.begin(), models.end(), selected_model_) == models.end()) {
            selected_model_ = state.default_model_for(selected_provider_);
        }
        ImGui::PushItemWidth(-1);
        if (ImGui::BeginCombo("##model_combo", selected_model_.c_str())) {
            for (const auto& m : models) {
                bool sel = (m == selected_model_);
                if (ImGui::Selectable(m.c_str(), sel)) selected_model_ = m;
                if (sel) ImGui::SetItemDefaultFocus();
            }
            ImGui::EndCombo();
        }
        ImGui::PopItemWidth();
    } else {
        ImGui::PushItemWidth(-1);
        ImGui::InputTextWithHint("##model_custom", "Model ID (e.g. gpt-4o-mini)", &selected_model_);
        ImGui::PopItemWidth();
    }

    // --- Connect / Disconnect ---
    ImGui::Spacing();
    // Connected status bar (docked at top of panel)
    if (state.is_connected()) {
        ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(0.10f, 0.24f, 0.16f, 0.75f));
        ImGui::BeginChild("connected_bar", ImVec2(0, 36), true, ImGuiWindowFlags_NoScrollbar);
        ImGui::TextColored(ImVec4(0.45f, 0.95f, 0.60f, 1.0f), "Connected");
        ImGui::SameLine();
        ImGui::Text("%s  /  %s", state.connected_provider_name().c_str(),
                    state.connected_model().c_str());
        ImGui::SameLine(0, 8);
        if (ImGui::SmallButton("Disconnect")) {
            state.disconnect();
            api_key_.clear();
            error_msg_.clear();
            Toasts::instance().add("Disconnected", ImVec4(0.9f, 0.8f, 0.4f, 1.0f));
        }
        ImGui::EndChild();
        ImGui::PopStyleColor();
    }

    // Connect button (shown when not connected)
    if (!state.is_connected()) {
        ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.16f, 0.47f, 0.82f, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.22f, 0.56f, 0.95f, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.12f, 0.38f, 0.70f, 1.0f));
        if (ImGui::Button("Connect model", ImVec2(-1, 30))) {
            // Just focus the API key field; user can type and click Connect again
            focus_key_ = true;
        }
        ImGui::PopStyleColor(3);
    }

    // --- Add custom provider (collapsed section) ---
    if (ImGui::CollapsingHeader("Add a custom provider")) {
        ImGui::InputTextWithHint("##cname", "Display name", &custom_name_);
        ImGui::InputTextWithHint("##curl", "Base URL (e.g. https://api.example.com/v1)", &custom_url_);
        ImGui::InputTextWithHint("##cmodel", "Model ID", &custom_model_);
        ImGui::InputTextWithHint("##ckey", "API key (optional)", &custom_key_,
                                 ImGuiInputTextFlags_Password);
        if (ImGui::Button("Add & connect", ImVec2(-1, 0))) {
            std::string err;
            if (state.add_custom_provider(custom_name_, custom_url_, custom_format_,
                                          custom_model_, custom_key_, err)) {
                custom_name_.clear();
                custom_url_.clear();
                custom_model_.clear();
                custom_key_.clear();
                Toasts::instance().add("Custom provider connected", ImVec4(0.45f, 0.95f, 0.60f, 1.0f));
            } else {
                error_msg_ = err;
            }
        }
    }

    // --- Error message ---
    if (!error_msg_.empty()) {
        ImGui::Spacing();
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 0.45f, 0.45f, 1.0f));
        ImGui::TextWrapped("%s", error_msg_.c_str());
        ImGui::PopStyleColor();
    }

    ImGui::End();
}

} // namespace omniagent::ui