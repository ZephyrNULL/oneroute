#pragma once

#include "core/types.h"
#include <curl/curl.h>
#include <string>
#include <map>

namespace omniagent::providers {

class HealthChecker {
public:
    // Ping a provider's models endpoint to check availability.
    // Returns HTTP status code, or -1 on transport error.
    static int probe(std::string_view base_url,
                     std::string_view models_endpoint,
                     int timeout_ms);

    // Fetch model list from an OpenAI-compatible provider.
    static std::vector<std::string> fetch_models(std::string_view base_url,
                                                  std::string_view models_endpoint,
                                                  std::string_view bearer_token,
                                                  int timeout_ms);
};

} // namespace omniagent::providers
