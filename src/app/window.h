#pragma once

#include "ui/imgui_backend.h"
#include <GLFW/glfw3.h>
#include <string>
#include <memory>

namespace omniagent::app {

class Window {
public:
    Window();
    ~Window();

    bool create(int width, int height, std::string_view title);
    void run();
    void shutdown();

    GLFWwindow* handle() const { return window_; }

private:
    ui::ImGuiBackend backend_;
    GLFWwindow* window_ = nullptr;
    int width_ = 0;
    int height_ = 0;
    bool running_ = false;
};

} // namespace omniagent::app
