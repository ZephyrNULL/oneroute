#pragma once

#include <imgui.h>
#include <string>
#include <vector>
#include <deque>

namespace omniagent::ui {

struct ChatMessage {
    std::string role;   // user, assistant, system
    std::string content;
    bool streaming = false;
};

class ChatPanel {
public:
    ChatPanel() = default;

    void render(bool* open);
    void add_user_message(std::string_view text);
    void set_streaming(bool streaming);
    void append_stream_token(std::string_view token);
    void finish_stream();

    const std::vector<ChatMessage>& messages() const { return messages_; }

private:
    std::vector<ChatMessage> messages_;
    std::string input_buffer_;
    bool streaming_ = false;
    size_t streaming_msg_idx_ = 0;
};

} // namespace omniagent::ui
