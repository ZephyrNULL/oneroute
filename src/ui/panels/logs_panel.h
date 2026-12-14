#pragma once

#include <imgui.h>
#include <vector>
#include <string>

namespace omniagent::ui {

class LogsPanel {
public:
    LogsPanel() = default;
    void render(bool* open);
    void add_log(std::string_view msg);

private:
    std::vector<std::string> logs_;
};

} // namespace omniagent::ui
