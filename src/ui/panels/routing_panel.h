#pragma once

#include <imgui.h>
#include <string>

namespace omniagent::ui {

class RoutingPanel {
public:
    RoutingPanel() = default;
    void render(bool* open);
};

} // namespace omniagent::ui
