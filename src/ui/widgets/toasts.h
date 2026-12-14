#pragma once

#include <imgui.h>
#include <string>
#include <deque>
#include <mutex>

namespace omniagent::ui {

struct Toast {
    std::string message;
    ImVec4 color = ImVec4(1.0f, 1.0f, 1.0f, 1.0f);
    float duration_seconds = 4.0f;
    float elapsed = 0.0f;
};

class Toasts {
public:
    static Toasts& instance();

    void add(std::string_view message,
             ImVec4 color = ImVec4(1.0f, 1.0f, 1.0f, 1.0f),
             float duration_seconds = 4.0f);

    void update(float delta_seconds);
    void render();

private:
    Toasts() = default;
    std::deque<Toast> toasts_;
    mutable std::mutex mutex_;
};

} // namespace omniagent::ui
