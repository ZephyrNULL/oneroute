#include "app/lifecycle.h"
#include "core/logging.h"
#include "core/config.h"

namespace omniagent::app {

void Lifecycle::initialize() {
    core::Logging::init();
    core::Config::instance().load("config/routing.json");
    core::Logging::logger()->info("OmniAgent lifecycle initialized");
}

void Lifecycle::shutdown() {
    core::Logging::logger()->info("OmniAgent lifecycle shutting down");
}

} // namespace omniagent::app
