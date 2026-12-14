#include "chat_panel.h"
#include <imgui.h>
#include <imgui_internal.h>

namespace omniagent::ui {

void ChatPanel::render(bool* open) {
    if (!ImGui::Begin("Chat", open)) {
        ImGui::End();
        return;
    }

    // Message area
    ImGui::BeginChild("chat_messages", ImVec2(0, -120), true);
    for (auto& m : messages_) {
        ImVec4 color = (m.role == "user") ? ImVec4(0.8f, 0.9f, 1.0f, 1.0f)
                     : (m.role == "assistant") ? ImVec4(0.9f, 0.8f, 0.9f, 1.0f)
                     : ImVec4(1.0f, 0.9f, 0.7f, 1.0f);
        ImGui::PushStyleColor(ImGuiCol_Text, color);
        ImGui::TextWrapped("%s: %s", m.role.c_str(), m.content.c_str());
        ImGui::PopStyleColor();
    }
    if (streaming_) {
        ImGui::TextColored(ImVec4(0.5f, 0.5f, 0.5f, 1.0f), "● streaming...");
    }
    ImGui::EndChild();

    if (ImGui::GetScrollY() >= ImGui::GetScrollMaxY())
        ImGui::SetScrollHereY(1.0f);

    // Input
    ImGui::Separator();
    ImGui::PushItemWidth(-1);
    if (ImGui::InputText("##chat_input", &input_buffer_,
                         ImGuiInputTextFlags_EnterReturnsTrue)) {
        if (!input_buffer_.empty()) {
            add_user_message(input_buffer_);
            input_buffer_.clear();
        }
    }
    ImGui::PopItemWidth();
    ImGui::SameLine();
    if (ImGui::Button("Send") && !input_buffer_.empty()) {
        add_user_message(input_buffer_);
        input_buffer_.clear();
    }
    ImGui::End();
}

void ChatPanel::add_user_message(std::string_view text) {
    messages_.push_back({"user", std::string(text)});
}

void ChatPanel::set_streaming(bool streaming) { streaming_ = streaming; }

void ChatPanel::append_stream_token(std::string_view token) {
    if (streaming_ && streaming_msg_idx_ < messages_.size()) {
        messages_[streaming_msg_idx_].content += token;
    }
}

void ChatPanel::finish_stream() {
    streaming_ = false;
}

} // namespace omniagent::ui
