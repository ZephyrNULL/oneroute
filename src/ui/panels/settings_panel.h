#pragma once

#include <imgui.h>

namespace omniagent::ui {

class SettingsPanel {
public:
    SettingsPanel() = default;
    void render(bool* open);

private:
    bool sensitive_ = false;
    bool gateway_enabled_ = false;
};

} // namespace omniagent::ui
