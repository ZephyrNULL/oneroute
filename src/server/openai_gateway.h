#pragma once

#include "core/types.h"
#include <string>
#include <atomic>
#include <thread>

namespace omniagent::server {

class OpenAIGateway {
public:
    OpenAIGateway();
    ~OpenAIGateway();

    // Start the gateway on 127.0.0.1:port. Returns port actually bound.
    uint16_t start(uint16_t port = 8765,
                   std::string_view api_key = {},
                   bool bind_localhost = true);

    void stop();

    bool is_running() const { return running_; }

private:
    std::thread server_thread_;
    std::atomic<bool> running_{false};
    uint16_t port_ = 8765;
    std::string api_key_;
};

} // namespace omniagent::server
