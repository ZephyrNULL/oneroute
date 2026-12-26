#include "ui/app_state.h"
#include "core/logging.h"
#include "core/secrets.h"
#include "providers/registry.h"
#include "providers/adapters/anthropic.h"
#include "providers/adapters/cohere.h"
#include "providers/adapters/gemini.h"
#include "providers/adapters/ollama.h"
#include "providers/adapters/openai_compatible.h"
#include <algorithm>
#include <cctype>
#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>

namespace omniagent::ui {

namespace {

std::string timestamp_now() {
    auto t = std::time(nullptr);
    std::tm local{};
    localtime_s(&local, &t);
    std::ostringstream ss;
    ss << std::put_time(&local, "%H:%M:%S");
    return ss.str();
}

std::unique_ptr<providers::Provider> make_adapter(const ProviderEntry& entry) {
    switch (entry.format) {
        case ApiFormat::Anthropic:
            return std::make_unique<providers::AnthropicAdapter>(entry);
        case ApiFormat::Gemini:
            return std::make_unique<providers::GeminiAdapter>(entry);
        case ApiFormat::Cohere:
            return std::make_unique<providers::CohereAdapter>(entry);
        case ApiFormat::Ollama:
            return std::make_unique<providers::OllamaAdapter>(entry);
        case ApiFormat::OpenAICompatible:
        case ApiFormat::AzureOpenAI:
        case ApiFormat::Custom:
            return std::make_unique<providers::OpenAICompatibleAdapter>(entry);
        default:
            return nullptr;
    }
}

std::string tier_name(ProviderTier tier) {
    switch (tier) {
        case ProviderTier::Free: return "free";
        case ProviderTier::Freemium: return "freemium";
        case ProviderTier::Paid: return "paid";
        case ProviderTier::Local: return "local";
        default: return "unknown";
    }
}

} // namespace

AppState& AppState::instance() {
    static AppState state;
    return state;
}

void AppState::initialize() {
    std::lock_guard<std::mutex> lock(mutex_);

    auto& secrets = core::SecretStore::instance();
    if (!secrets.is_unlocked()) {
        // Empty passphrase works for a fresh vault; DPAPI entries do not require
        // a passphrase once unlocked. If an existing vault uses a custom
        // passphrase, secrets simply stay unavailable for this session.
        secrets.unlock("");
    }

    auto& registry = providers::Registry::instance();
    registry.load_directory("providers");
    providers_ = registry.all();
    std::sort(providers_.begin(), providers_.end(),
              [](const ProviderEntry& a, const ProviderEntry& b) {
                  return a.display_name < b.display_name;
              });

    quick_ids_ = {"openai", "anthropic", "openrouter", "groq",
                  "google-gemini", "deepseek-deepseek-chat", "ollama", "lmstudio"};
    activity_.push_back("[" + timestamp_now() + "] Loaded " +
                        std::to_string(providers_.size()) + " provider definitions");
}

std::vector<ProviderEntry> AppState::providers() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return providers_;
}

const std::vector<std::string>& AppState::quick_connect_ids() const {
    return quick_ids_;
}

std::optional<ProviderEntry> AppState::find_provider(std::string_view id) const {
    return providers::Registry::instance().get(id);
}

std::vector<std::string> AppState::models_for(std::string_view provider_id) const {
    auto entry = find_provider(provider_id);
    if (!entry) return {};
    std::vector<std::string> models;
    for (const auto& [id, _] : entry->models) models.push_back(id);
    for (const auto& m : entry->static_models) {
        if (std::find(models.begin(), models.end(), m) == models.end()) models.push_back(m);
    }
    std::sort(models.begin(), models.end());
    return models;
}

std::string AppState::default_model_for(std::string_view provider_id) const {
    auto models = models_for(provider_id);
    return models.empty() ? std::string() : models.front();
}

bool AppState::requires_api_key(std::string_view provider_id) const {
    auto entry = find_provider(provider_id);
    if (!entry) {
        // Provider not found in registry; treat as needing API key
        // (most quick-connect providers are online services)
        return true;
    }
    return entry->auth != AuthType::None;
}

bool AppState::is_connected() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return !connected_id_.empty() && !connected_model_.empty();
}

const std::string& AppState::connected_provider_id() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return connected_id_;
}

const std::string& AppState::connected_provider_name() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return connected_name_;
}

const std::string& AppState::connected_model() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return connected_model_;
}

bool AppState::connect(std::string_view provider_id,
                       std::string_view model,
                       std::string_view api_key,
                       std::string& error) {
    auto entry = find_provider(provider_id);
    if (!entry) {
        error = "Unknown provider '" + std::string(provider_id) + "'";
        return false;
    }
    std::string chosen_model = model.empty() ? default_model_for(provider_id) : std::string(model);
    if (chosen_model.empty()) {
        error = "Please choose a model for " + entry->display_name;
        return false;
    }
    bool needs_key = requires_api_key(provider_id);
    bool has_key = !std::string(api_key).empty();
    if (needs_key && !has_key) {
        error = "An API key is required for " + entry->display_name;
        return false;
    }

    std::lock_guard<std::mutex> lock(mutex_);
    if (!key_ref_.empty()) core::SecretStore::instance().remove(key_ref_);
    key_ref_.clear();
    api_key_ = std::string(api_key);
    if (!api_key_.empty()) {
        key_ref_ = core::SecretStore::instance().store(provider_id, "default", api_key_);
    }
    connected_id_ = std::string(provider_id);
    connected_name_ = entry->display_name;
    connected_model_ = chosen_model;
    append_activity("[" + timestamp_now() + "] Connected " + connected_name_ +
                    " (" + chosen_model + ", " + tier_name(entry->tier) + ")");
    core::Logging::logger()->info("Connected provider {} with model {}",
                                  connected_id_, connected_model_);
    error.clear();
    return true;
}

bool AppState::select_model(std::string_view model, std::string& error) {
    std::lock_guard<std::mutex> lock(mutex_);
    if (connected_id_.empty()) {
        error = "Connect a provider first.";
        return false;
    }
    auto models = models_for(connected_id_);
    if (std::find(models.begin(), models.end(), std::string(model)) == models.end() &&
        std::string(model) != connected_model_) {
        error = "Model is not listed for " + connected_name_ + ".";
        return false;
    }
    connected_model_ = std::string(model);
    append_activity("[" + timestamp_now() + "] Switched model to " + connected_model_);
    error.clear();
    return true;
}

void AppState::disconnect() {
    std::lock_guard<std::mutex> lock(mutex_);
    if (!key_ref_.empty()) core::SecretStore::instance().remove(key_ref_);
    key_ref_.clear();
    api_key_.clear();
    if (!connected_id_.empty()) {
        append_activity("[" + timestamp_now() + "] Disconnected " + connected_name_);
    }
    connected_id_.clear();
    connected_name_.clear();
    connected_model_.clear();
}

providers::ChatResponse AppState::send_chat(
    const std::vector<providers::ChatMessage>& messages) {
    providers::ChatResponse resp;
    std::string id, name, model, key;
    {
        std::lock_guard<std::mutex> lock(mutex_);
        id = connected_id_;
        name = connected_name_;
        model = connected_model_;
        key = api_key_;
    }
    if (id.empty() || model.empty()) {
        resp.error = "No model connected. Choose a provider and model on the left first.";
        return resp;
    }
    auto entry = find_provider(id);
    if (!entry) {
        resp.error = "Configured provider '" + id + "' is not in the registry.";
        return resp;
    }
    auto adapter = make_adapter(*entry);
    if (!adapter) {
        resp.error = "This provider format is not supported for direct chat yet.";
        return resp;
    }
    adapter->set_api_key(key);

    providers::ChatRequest req;
    req.model = model;
    req.messages = messages;
    auto mit = entry->models.find(model);
    if (mit != entry->models.end()) req.context_window = mit->second.context_window;

    auto start = Clock::now();
    resp = adapter->chat(req);
    double latency = std::chrono::duration<double, std::milli>(Clock::now() - start).count();

    std::lock_guard<std::mutex> lock(mutex_);
    ++usage_.requests;
    if (!resp.error.empty()) ++usage_.failed_requests;
    usage_.tokens_in += resp.tokens_in;
    usage_.tokens_out += resp.tokens_out;
    usage_.estimated_cost_usd += adapter->estimate_cost(model, resp.tokens_in, resp.tokens_out);
    usage_.latency_ms.push_back(latency);
    if (usage_.latency_ms.size() > 120) usage_.latency_ms.erase(usage_.latency_ms.begin());

    if (resp.error.empty()) {
        append_activity("[" + timestamp_now() + "] " + name + "/" + model +
                        " replied in " + std::to_string(static_cast<int>(latency)) +
                        " ms (" + std::to_string(resp.tokens_in) + " in / " +
                        std::to_string(resp.tokens_out) + " out)");
    } else {
        append_activity("[" + timestamp_now() + "] Error from " + name + ": " + resp.error);
    }
    return resp;
}

bool AppState::add_custom_provider(std::string display_name,
                                   std::string base_url,
                                   std::string api_format,
                                   std::string model,
                                   std::string api_key,
                                   std::string& error) {
    if (display_name.empty() || base_url.empty() || model.empty()) {
        error = "Display name, base URL and model are all required.";
        return false;
    }
    ProviderEntry entry;
    entry.id = "custom-" + display_name;
    std::transform(entry.id.begin(), entry.id.end(), entry.id.begin(),
                   [](unsigned char c) { return std::isalnum(c) ? static_cast<char>(std::tolower(c)) : '-'; });
    entry.display_name = std::move(display_name);
    entry.base_url = std::move(base_url);
    entry.auth = api_key.empty() ? AuthType::None : AuthType::Bearer;
    entry.format = (api_format == "anthropic") ? ApiFormat::Anthropic : ApiFormat::OpenAICompatible;
    entry.tier = ProviderTier::Unknown;
    entry.static_models.push_back(model);
    entry.capabilities = Capability::Chat;

    if (!providers::Registry::instance().add_provider(entry)) {
        error = "Could not register the provider. Check the URL and model.";
        return false;
    }
    std::lock_guard<std::mutex> lock(mutex_);
    providers_ = providers::Registry::instance().all();
    std::sort(providers_.begin(), providers_.end(),
              [](const ProviderEntry& a, const ProviderEntry& b) {
                  return a.display_name < b.display_name;
              });
    return connect(entry.id, model, api_key, error);
}

SessionUsage AppState::usage() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return usage_;
}

std::vector<std::string> AppState::activity_log() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return activity_;
}

void AppState::append_activity(std::string message) {
    activity_.push_back(std::move(message));
    if (activity_.size() > 500) activity_.erase(activity_.begin());
}

void AppState::record_activity(std::string message) {
    std::lock_guard<std::mutex> lock(mutex_);
    append_activity(std::move(message));
}

} // namespace omniagent::ui
