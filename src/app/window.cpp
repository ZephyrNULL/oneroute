#include "app/window.h"
#include "app/lifecycle.h"
#include "core/logging.h"
#include "ui/imgui_backend.h"
#include "ui/main_window.h"
#include <GLFW/glfw3.h>

namespace omniagent::app {

Window::Window() {}
Window::~Window() { shutdown(); }

bool Window::create(int width, int height, std::string_view title) {
    if (!glfwInit()) return false;

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

#if defined(__APPLE__)
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

    width_ = width;
    height_ = height;
    window_ = glfwCreateWindow(width_, height_, std::string(title).c_str(), nullptr, nullptr);
    if (!window_) {
        glfwTerminate();
        return false;
    }
    glfwMakeContextCurrent(window_);
    glfwSwapInterval(1);

    if (!ui::ImGuiBackend::init(window_)) return false;
    return true;
}

void Window::run() {
    running_ = true;

    ui::MainWindow main_window;

    while (!glfwWindowShouldClose(window_) && running_) {
        glfwPollEvents();
        ui::ImGuiBackend::new_frame();

        main_window.render();

        ui::ImGuiBackend::render();
        glfwSwapBuffers(window_);
    }

    ui::ImGuiBackend::shutdown();
    glfwDestroyWindow(window_);
    glfwTerminate();
}

void Window::shutdown() {
    running_ = false;
    if (window_) {
        glfwSetWindowShouldClose(window_, GLFW_TRUE);
    }
}

} // namespace omniagent::app
