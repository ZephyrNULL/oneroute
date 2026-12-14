#pragma once

#include <imgui.h>

namespace omniagent::ui {

class Theme {
public:
    enum class Type { Dark, Light };

    static void apply(Type type);
    static Type current();
    static void toggle();

private:
    static Type current_type_;
};

} // namespace omniagent::ui
