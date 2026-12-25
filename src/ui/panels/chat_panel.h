#pragma once

#include <imgui.h>
#include <string>
#include <vector>

namespace omniagent::ui {

struct ChatMessage {
    std::string role;   // user, assistant, system, error
    std::string content;
    std::string time;
};

class ChatPanel {
public:
    ChatPanel() = default;

    void render(bool* open);
    void new_chat();
    void focus_input();
    bool consume_connect_request();

    void add_user_message(std::string_view text);
    void set_streaming(bool streaming) { streaming_ = streaming; }
    void append_stream_token(std::string_view token);
    void finish_stream();

private:
    void send_pending();
    void render_welcome(const char* model_name);
    std::string now_time() const;

    std::vector<ChatMessage> messages_;
    std::string input_buffer_;
    bool streaming_ = false;
    bool waiting_ = false;
    bool pending_send_ = false;
    bool scroll_to_bottom_ = true;
    bool focus_input_ = false;
    bool connect_request_ = false;
    size_t streaming_msg_idx_ = 0;
};

} // namespace omniagent::ui
