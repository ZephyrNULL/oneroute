#pragma once

#include <string>
#include <string_view>
#include <memory>
#include <spdlog/spdlog.h>

namespace omniagent::core {

class Logging {
public:
    static void init(bool console = true, bool file = true,
                     std::string_view log_dir = "logs",
                     spdlog::level::level_enum level = spdlog::level::info);

    static std::shared_ptr<spdlog::logger> logger(std::string_view name = "omniagent");

    static void redact_secret(std::string_view text, std::string& out);

private:
    static std::shared_ptr<spdlog::logger> main_logger_;
};

} // namespace omniagent::core
