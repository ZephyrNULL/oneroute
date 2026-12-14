#pragma once

#include <imgui.h>

namespace omniagent::ui {

class ToolsPanel {
public:
    ToolsPanel() = default;
    void render(bool* open);
};

} // namespace omniagent::ui
