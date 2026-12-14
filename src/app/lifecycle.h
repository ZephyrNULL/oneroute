#pragma once

#include <string>

namespace omniagent::app {

class Lifecycle {
public:
    static void initialize();
    static void shutdown();
};

} // namespace omniagent::app
