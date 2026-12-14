#pragma once

#include <imgui.h>
#include <string>
#include <vector>

namespace omniagent::providers { struct ProviderEntry; }

namespace omniagent::ui {

class ProvidersPanel {
public:
    ProvidersPanel() = default;

    void render(bool* open);

    void set_providers(const std::vector<providers::ProviderEntry>& providers) {
        providers_ = providers;
    }

private:
    std::vector<providers::ProviderEntry> providers_;
    int selected_idx_ = -1;
    std::string new_provider_url_;
    std::string new_provider_key_;
};

} // namespace omniagent::ui
