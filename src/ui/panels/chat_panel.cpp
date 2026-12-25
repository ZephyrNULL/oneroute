#include "chat_panel.h"
#include "ui/app_state.h"
#include "ui/widgets/toasts.h"
#include <imgui.h>
#include <imgui_stdlib.h>
#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>

namespace omniagent::ui {

namespace {

void right_align(float width) {
    float free = ImGui::GetContentRegionAvail().x - width - ImGui::GetStyle().ItemSpacing.x;
    if (free > 0.0f) ImGui::SameLine(0.0f, free);
}

} // namespace

std::string ChatPanel::now_time() const {
    auto t = std::time(nullptr);
    std::tm local{};
    localtime_s(&local, &t);
    std::ostringstream ss;
    ss << std::put_time(&local, "%H:%M");
    return ss.str();
}

void ChatPanel::new_chat() {
    messages_.clear();
    scroll_to_bottom_ = true;
}

void ChatPanel::focus_input() {
    focus_input_ = true;
}

bool ChatPanel::consume_connect_request() {
    bool req = connect_request_;
    connect_request_ = false;
    return req;
}

void ChatPanel::add_user_message(std::string_view text) {
    if (text.empty()) return;
    messages_.push_back({"user", std::string(text), now_time()});
    pending_send_ = true;
    scroll_to_bottom_ = true;
}

void ChatPanel::append_stream_token(std::string_view token) {
    if (streaming_ && streaming_msg_idx_ < messages_.size()) {
        messages_[streaming_msg_idx_].content += token;
    }
}

void ChatPanel::finish_stream() { streaming_ = false; }

void ChatPanel::send_pending() {
    auto& state = AppState::instance();
    std::vector<providers::ChatMessage> req_messages;
    for (const auto& m : messages_) {
        if (m.role != "error" && !m.content.empty()) {
            req_messages.push_back({m.role, m.content, "", ""});
        }
    }
    auto resp = state.send_chat(req_messages);
    if (resp.error.empty()) {
        messages_.push_back({"assistant", resp.content.empty() ? "(empty response)" : resp.content,
                             now_time()});
    } else {
        messages_.push_back({"error", resp.error, now_time()});
    }
    scroll_to_bottom_ = true;
}

void ChatPanel::render_welcome(const char* model_name) {
    ImGui::Spacing();
    ImGui::Spacing();
    ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.45f, 0.76f, 1.0f, 1.0f));
    ImGui::Text("Ready to chat");
    ImGui::PopStyleColor();
    ImGui::TextWrapped("Messages go to %s. Ask a question or try one of these:",
                       model_name ? model_name : "your model");
    ImGui::Spacing();

    const char* examples[] = {
        "Explain quantum computing in three simple sentences",
        "Write a small C++ program that prints the current date",
        "Give me 5 practical tips for better C++ error handling"
    };
    for (const char* prompt : examples) {
        std::string label = std::string(">  ") + prompt;
        if (ImGui::Button(label.c_str(), ImVec2(-1, 0))) add_user_message(prompt);
    }
}

void ChatPanel::render(bool* open) {
    if (!ImGui::Begin("Chat", open)) {
        ImGui::End();
        return;
    }

    auto& state = AppState::instance();
    bool connected = state.is_connected();
    std::string model_label = connected
        ? (state.connected_provider_name() + "  /  " + state.connected_model())
        : std::string("No model connected");

    // Header toolbar
    ImGui::PushStyleColor(ImGuiCol_Text,
                          connected ? ImVec4(0.45f, 0.95f, 0.60f, 1.0f)
                                    : ImVec4(1.0f, 0.78f, 0.38f, 1.0f));
    ImGui::Text("%s  %s", connected ? "●" : "○", model_label.c_str());
    ImGui::PopStyleColor();
    ImGui::SameLine();
    if (!connected) {
        ImGui::SameLine(0, 12);
        ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.16f, 0.47f, 0.82f, 1.0f));
        if (ImGui::SmallButton("Connect a model")) connect_request_ = true;
        ImGui::PopStyleColor();
        right_align(150.0f);
    }
    right_align(150.0f);
    if (ImGui::SmallButton("New chat")) new_chat();
    ImGui::SameLine();
    if (ImGui::SmallButton("Clear")) new_chat();
    ImGui::Separator();

    // One-frame "thinking" indicator before the synchronous request.
    if (pending_send_) {
        pending_send_ = false;
        waiting_ = true;
    } else if (waiting_) {
        waiting_ = false;
        send_pending();
    }

    // Message area
    ImGui::BeginChild("chat_messages", ImVec2(0, -76), false, ImGuiChildFlags_AlwaysUseWindowPadding);
    if (!connected && messages_.empty()) {
        ImGui::Spacing();
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.45f, 0.76f, 1.0f, 1.0f));
        ImGui::Text("Welcome to OmniAgent");
        ImGui::PopStyleColor();
        ImGui::TextWrapped("Your workspace for chatting with any AI provider, with failover and cost tracking.");
        ImGui::Spacing();
        ImGui::Text("Get started in 3 steps:");
        ImGui::BulletText("1. Choose a provider in the left panel (OpenAI, Anthropic, Groq, Ollama, ...)");
        ImGui::BulletText("2. Paste its API key and pick a model, then click Connect model");
        ImGui::BulletText("3. Type a message below and press Enter");
        ImGui::Spacing();
        ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.16f, 0.47f, 0.82f, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.22f, 0.56f, 0.95f, 1.0f));
        if (ImGui::Button("Connect a model now", ImVec2(220, 34))) connect_request_ = true;
        ImGui::PopStyleColor(2);
        ImGui::Spacing();
        ImGui::TextDisabled("Tip: Press Ctrl+K to open the command palette.");
    } else if (messages_.empty()) {
        render_welcome(state.connected_model().c_str());
    } else {
        for (const auto& m : messages_) {
            ImVec4 accent = (m.role == "user") ? ImVec4(0.45f, 0.76f, 1.0f, 1.0f)
                          : (m.role == "error") ? ImVec4(1.0f, 0.45f, 0.45f, 1.0f)
                          : ImVec4(0.50f, 0.92f, 0.62f, 1.0f);
            const char* who = (m.role == "user") ? "You"
                            : (m.role == "error") ? "Connection error"
                            : "Assistant";
            ImGui::PushStyleColor(ImGuiCol_Text, accent);
            ImGui::Text("%s", who);
            ImGui::PopStyleColor();
            ImGui::SameLine();
            ImGui::TextDisabled("%s", m.time.c_str());
            ImGui::Indent(10.0f);
            if (m.role == "error") {
                ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 0.65f, 0.65f, 1.0f));
            }
            ImGui::TextWrapped("%s", m.content.c_str());
            if (m.role == "error") ImGui::PopStyleColor();
            ImGui::Unindent(10.0f);
            ImGui::Spacing();
            ImGui::Separator();
        }
        if (waiting_ || pending_send_ || streaming_) {
            ImGui::TextColored(ImVec4(0.6f, 0.75f, 0.95f, 1.0f), "Thinking...");
        }
        if (scroll_to_bottom_) {
            ImGui::SetScrollHereY(1.0f);
            scroll_to_bottom_ = false;
        }
    }
    ImGui::EndChild();

    // Composer
    ImGui::Separator();
    if (focus_input_) {
        ImGui::SetKeyboardFocusHere();
        focus_input_ = false;
    }
    ImGui::PushItemWidth(-1);
    bool sent = ImGui::InputTextMultiline(
        "##chat_input", &input_buffer_, ImVec2(0, 46),
        ImGuiInputTextFlags_EnterReturnsTrue | ImGuiInputTextFlags_CtrlEnterForNewLine,
        nullptr, nullptr);
    ImGui::PopItemWidth();

    bool can_send = !input_buffer_.empty() && connected && !waiting_ && !pending_send_;
    if (!connected) {
        ImGui::TextDisabled("Connect a model on the left to enable chatting.");
        right_align(76.0f);
        ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.20f, 0.20f, 0.22f, 1.0f));
        ImGui::Button("Send", ImVec2(76, 24));
        ImGui::PopStyleColor();
    } else {
        ImGui::TextDisabled("Enter to send · Ctrl+Enter for new line");
        right_align(76.0f);
        if (can_send && (sent || ImGui::Button("Send", ImVec2(76, 24)))) {
            std::string text = input_buffer_;
            input_buffer_.clear();
            add_user_message(text);
            ImGui::SetKeyboardFocusHere(-1);
        } else if (!can_send) {
            ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.20f, 0.20f, 0.22f, 1.0f));
            ImGui::Button("Send", ImVec2(76, 24));
            ImGui::PopStyleColor();
        }
    }

    ImGui::End();
}

} // namespace omniagent::ui
