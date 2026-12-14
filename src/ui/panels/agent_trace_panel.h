#pragma once

#include <imgui.h>
#include <vector>
#include <string>
#include "agent/loop.h"

namespace omniagent::ui {

class AgentTracePanel {
public:
    AgentTracePanel() = default;
    void render(bool* open);
    void set_trace(const std::vector<agent::AgentStep>& trace) { trace_ = trace; }

private:
    std::vector<agent::AgentStep> trace_;
};

} // namespace omniagent::ui
