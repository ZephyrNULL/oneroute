#pragma once

#include <imgui.h>
#include <vector>
#include <string>

namespace omniagent::ui {

class ModelsPanel {
public:
    ModelsPanel() = default;
    void render(bool* open);
};

} // namespace omniagent::ui
