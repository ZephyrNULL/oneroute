#pragma once

#include <string>

namespace omniagent::ui {

class ImGuiBackend {
public:
    ImGuiBackend() = default;
    ~ImGuiBackend() = default;

    bool init(void* glfw_window);
    void new_frame();
    void render();
    void shutdown();

    static void set_dpi_scale(float scale);

private:
    bool initialized_ = false;
};

} // namespace omniagent::ui
