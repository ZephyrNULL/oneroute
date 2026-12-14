#include "ui/theme.h"

namespace omniagent::ui {

Theme::Type Theme::current_type_ = Theme::Type::Dark;

void Theme::apply(Type type) {
    current_type_ = type;
    ImGuiStyle& style = ImGui::GetStyle();
    if (type == Type::Dark) {
        ImGui::StyleColorsDark();
        style.Colors[ImGuiCol_WindowBg] = ImVec4(0.09f, 0.09f, 0.10f, 1.00f);
        style.Colors[ImGuiCol_DockingEmptyBg] = ImVec4(0.08f, 0.08f, 0.09f, 1.00f);
    } else {
        ImGui::StyleColorsLight();
        style.Colors[ImGuiCol_WindowBg] = ImVec4(0.95f, 0.95f, 0.97f, 1.00f);
    }
}

Theme::Type Theme::current() { return current_type_; }

void Theme::toggle() {
    apply(current_type_ == Type::Dark ? Type::Light : Type::Dark);
}

} // namespace omniagent::ui
