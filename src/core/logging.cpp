#include "core/logging.h"
#include <spdlog/sinks/basic_file_sink.h>
#include <spdlog/sinks/stdout_color_sinks.h>
#include <algorithm>
#include <cctype>

namespace omniagent::core {

std::shared_ptr<spdlog::logger> Logging::main_logger_ = nullptr;

void Logging::init(bool console, bool file, std::string_view log_dir,
                   spdlog::level::level_enum level) {
    try {
        std::vector<spdlog::sink_ptr> sinks;
        if (console) {
            auto c = std::make_shared<spdlog::sinks::stdout_color_sink_mt>();
            c->set_level(level);
            sinks.push_back(c);
        }
        if (file) {
            auto f = std::make_shared<spdlog::sinks::basic_file_sink_mt>(
                std::string(log_dir) + "/omniagent.log", true);
            f->set_level(level);
            sinks.push_back(f);
        }
        main_logger_ = std::make_shared<spdlog::logger>("omniagent", sinks.begin(), sinks.end());
        main_logger_->set_level(level);
        main_logger_->flush_on(spdlog::level::err);
        spdlog::register_logger(main_logger_);
    } catch (const std::exception& e) {
        // Fallback: minimal console logging
        main_logger_ = spdlog::stdout_color_mt("omniagent");
        main_logger_->set_level(level);
    }
}

std::shared_ptr<spdlog::logger> Logging::logger(std::string_view name) {
    if (main_logger_) return main_logger_;
    auto l = spdlog::get(std::string(name));
    if (!l) l = spdlog::stdout_color_mt(std::string(name));
    return l;
}

void Logging::redact_secret(std::string_view text, std::string& out) {
    out.clear();
    out.reserve(text.size());
    // Redact anything that looks like a bearer token or API key (sk-, etc.)
    for (size_t i = 0; i < text.size(); ++i) {
        // Simple heuristic: if we see sk- or similar, redact following 24 chars
        if (text.substr(i, 3) == "sk-") {
            out += "sk-REDACTED";
            i += 7; // skip "sk-REDA" portion of original
            size_t end = std::min(text.size(), i + 20);
            i = end - 1;
        } else if (text.substr(i, 7) == "Bearer ") {
            out += "Bearer REDACTED";
            i += 7;
            size_t end = std::min(text.size(), i + 40);
            i = end - 1;
        } else {
            out += text[i];
        }
    }
}

} // namespace omniagent::core
