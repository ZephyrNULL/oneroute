#pragma once

#include <imgui.h>

namespace omniagent::ui {

class UsagePanel {
public:
    UsagePanel() = default;
    void render(bool* open);
};

} // namespace omniagent::ui
