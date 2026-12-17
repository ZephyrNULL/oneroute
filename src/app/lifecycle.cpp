#include "app/lifecycle.h"
#include "core/logging.h"
#include "core/config.h"

namespace omniagent::app {

void Lifecycle::initialize() {
    core::init_logging();
    core::Config::instance().load_default();
    core::log_info("OmniAgent lifecycle initialized");
}

void Lifecycle::shutdown() {
    core::log_info("OmniAgent lifecycle shutting down");
}

} // namespace omniagent::app
