#include "server/openai_gateway.h"
#include "core/logging.h"
#include "providers/registry.h"
#include "router/router.h"
#include <httplib.h>
#include <nlohmann/json.hpp>
#include <sstream>

namespace omniagent::server {

OpenAIGateway::OpenAIGateway() {}
OpenAIGateway::~OpenAIGateway() { stop(); }

uint16_t OpenAIGateway::start(uint16_t port,
                               std::string_view api_key,
                               bool bind_localhost) {
    port_ = port;
    api_key_ = std::string(api_key);
    running_ = true;

    server_thread_ = std::thread([this, bind_localhost]() {
        httplib::Server svr;

        std::string bind_addr = bind_localhost ? "127.0.0.1" : "0.0.0.0";

        // Middleware: API key auth
        svr.set_default_headers({{"Server", "OmniAgent Gateway"}});

        // GET /v1/models
        svr.Get("/v1/models", [&](const httplib::Request&, httplib::Response& res) {
            nlohmann::json j;
            j["object"] = "list";
            j["data"] = nlohmann::json::array();
            res.set_content(j.dump(), "application/json");
        });

        // POST /v1/chat/completions
        svr.Post("/v1/chat/completions", [&](const httplib::Request& req, httplib::Response& res) {
            // Auth check
            if (!api_key_.empty()) {
                auto auth = req.get_header_value("Authorization");
                if (auth != "Bearer " + api_key_) {
                    res.status = 401;
                    res.set_content("Unauthorized", "text/plain");
                    return;
                }
            }

            try {
                auto j = nlohmann::json::parse(req.body);
                omniagent::providers::ChatRequest chat_req;
                chat_req.model = j.value("model", "");
                chat_req.temperature = j.value("temperature", 0.7);
                chat_req.top_p = j.value("top_p", 1.0);
                chat_req.max_tokens = j.value("max_tokens", 0u);
                chat_req.stream = j.value("stream", false);
                chat_req.json_mode = j.contains("response_format");

                for (auto& m : j["messages"]) {
                    omniagent::providers::ChatMessage cm;
                    cm.role = m.value("role", "");
                    cm.content = m.value("content", "");
                    chat_req.messages.push_back(std::move(cm));
                }

                // Get eligible providers from registry
                auto providers = omniagent::providers::Registry::instance().all();

                auto& router = omniagent::router::Router::instance();
                auto resp = router.chat(chat_req, providers, false);

                nlohmann::json result;
                result["id"] = "chatcmpl-omniagent";
                result["object"] = "chat.completion";
                result["created"] = (int64_t)std::time(nullptr);
                result["model"] = chat_req.model;
                nlohmann::json choices = nlohmann::json::array();
                nlohmann::json choice;
                choice["index"] = 0;
                choice["message"] = {{"role", "assistant"}, {"content", resp.content}};
                choice["finish_reason"] = resp.finished ? "stop" : "length";
                choices.push_back(choice);
                result["choices"] = choices;
                nlohmann::json usage;
                usage["prompt_tokens"] = (int64_t)resp.tokens_in;
                usage["completion_tokens"] = (int64_t)resp.tokens_out;
                usage["total_tokens"] = (int64_t)(resp.tokens_in + resp.tokens_out);
                result["usage"] = usage;

                // Failover headers
                auto attempts = router.last_attempts();
                if (!attempts.empty()) {
                    res.set_header("X-OmniAgent-Provider", attempts.back().provider_id);
                    res.set_header("X-OmniAgent-Attempts", std::to_string(attempts.size()));
                    res.set_header("X-OmniAgent-Failover", attempts.size() > 1 ? "true" : "false");
                }

                res.set_content(result.dump(), "application/json");
            } catch (const std::exception& e) {
                res.status = 500;
                res.set_content(e.what(), "text/plain");
            }
        });

        // GET /v1/embeddings (stub)
        svr.Post("/v1/embeddings", [&](const httplib::Request&, httplib::Response& res) {
            res.status = 501;
            res.set_content("Not implemented", "text/plain");
        });

        svr.listen(bind_addr.c_str(), port_);
        running_ = false;
    });

    return port_;
}

void OpenAIGateway::stop() {
    running_ = false;
    if (server_thread_.joinable()) {
        server_thread_.join();
    }
}

} // namespace omniagent::server
