#pragma once

#include <imgui.h>
#include <string>
#include <vector>
#include <functional>

namespace omniagent::ui {

struct CommandPaletteItem {
    std::string label;
    std::string description;
    std::string shortcut;     // e.g. "Ctrl+K"
    std::function<void()> callback;
};

class CommandPalette {
public:
    CommandPalette() = default;

    void set_open(bool open) { open_ = open; }
    bool is_open() const { return open_; }

    void add_command(CommandPaletteItem cmd);
    void render();

    // Call this once per frame with the ImGui context to register the
    // global Ctrl+K shortcut.
    void check_shortcut();

private:
    bool open_ = false;
    std::string filter_;
    std::vector<CommandPaletteItem> commands_;
    int selected_idx_ = 0;
};

} // namespace omniagent::ui
