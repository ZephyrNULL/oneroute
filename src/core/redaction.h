#pragma once

#include <string>
#include <string_view>

namespace omniagent::core {

// Redact API keys and secrets from text for safe logging/UI.
std::string redact(std::string_view text);

// Redact a specific key value (e.g. "sk-...") replacing with placeholder.
std::string redact_key(std::string_view text, std::string_view key);

// Check if text contains a likely secret pattern.
bool contains_secret(std::string_view text);

} // namespace omniagent::core
