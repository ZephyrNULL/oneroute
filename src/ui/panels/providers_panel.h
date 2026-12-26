#pragma once

#include <imgui.h>
#include <string>

namespace omniagent::ui {

class ProvidersPanel {
public:
    ProvidersPanel() = default;

    void render(bool* open);
    void focus_connect();

private:
    std::string selected_provider_ = "openai";
    std::string selected_model_;
    std::string api_key_;
    std::string filter_;
    std::string error_msg_;
    bool show_all_ = false;
    bool show_custom_ = false;
    bool focus_key_ = false;

    std::string custom_name_;
    std::string custom_url_;
    std::string custom_format_ = "openai-compatible";
    std::string custom_model_;
    std::string custom_key_;
};

} // namespace omniagent::ui
