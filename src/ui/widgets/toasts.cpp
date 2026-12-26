#include "toasts.h"
#include <imgui.h>

namespace omniagent::ui {

Toasts& Toasts::instance() {
    static Toasts t;
    return t;
}

void Toasts::add(std::string_view message,
                  ImVec4 color,
                  float duration_seconds) {
    std::lock_guard<std::mutex> lock(mutex_);
    Toast t;
    t.message = message;
    t.color = color;
    t.duration_seconds = duration_seconds;
    t.elapsed = 0.0f;
    toasts_.push_back(std::move(t));
    while (toasts_.size() > 8) toasts_.pop_front();
}

void Toasts::update(float delta_seconds) {
    std::lock_guard<std::mutex> lock(mutex_);
    for (auto& t : toasts_) t.elapsed += delta_seconds;
    while (!toasts_.empty() && toasts_.front().elapsed >= toasts_.front().duration_seconds)
        toasts_.pop_front();
}

void Toasts::render() {
    std::lock_guard<std::mutex> lock(mutex_);
    if (toasts_.empty()) return;

    ImGuiViewport* vp = ImGui::GetMainViewport();
    ImVec2 pos(vp->Pos.x + 20.0f, vp->Pos.y + vp->Size.y - 80.0f);
    ImGui::SetNextWindowPos(pos, ImGuiCond_Always);
    ImGui::SetNextWindowSize(ImVec2(400, 0));
    ImGui::Begin("##toasts", nullptr,
                 ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoInputs |
                     ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoScrollbar |
                     ImGuiWindowFlags_NoFocusOnAppearing | ImGuiWindowFlags_NoNav);

    for (auto& t : toasts_) {
        float alpha = 1.0f;
        if (t.elapsed > t.duration_seconds - 1.0f)
            alpha = (t.duration_seconds - t.elapsed);
        ImVec4 c = t.color;
        c.w = alpha;
        ImGui::PushStyleColor(ImGuiCol_Text, c);
        ImGui::TextWrapped("%s", t.message.c_str());
        ImGui::PopStyleColor();
    }

    ImGui::End();
}

} // namespace omniagent::ui
