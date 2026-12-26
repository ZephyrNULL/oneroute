#include "app/window.h"
#include "app/lifecycle.h"
#include "core/logging.h"
#include "core/config.h"
#include "core/secrets.h"
#include "core/database.h"
#include "ui/imgui_backend.h"
#include "ui/main_window.h"
#include "ui/app_state.h"
#include <filesystem>
#include <iostream>

int main(int argc, char** argv) {
    std::filesystem::create_directories("data");

    // Initialize logging
    omniagent::core::Logging::init(true, true, "logs", spdlog::level::info);
    auto log = omniagent::core::Logging::logger();
    log->info("OmniAgent starting...");

    // Initialize config
    auto& config = omniagent::core::Config::instance();
    config.set_data_dir("data");

    // Initialize database
    auto& db = omniagent::core::Database::instance();
    if (!db.open("data/omniagent.db")) {
        log->error("Failed to open database");
        return 1;
    }

    // Initialize secret store
    auto& secrets = omniagent::core::SecretStore::instance();
    secrets.initialize("data/secrets.vault");

    // Initialize UI state (loads providers, sets up connected model, etc.)
    omniagent::ui::AppState::instance().initialize();

    // Create and run the application window
    omniagent::app::Window window;
    if (!window.create(1200, 800, "OmniAgent")) {
        log->error("Failed to create window");
        return 1;
    }

    window.run();
    return 0;
}
