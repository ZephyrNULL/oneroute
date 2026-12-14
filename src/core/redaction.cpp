#include "core/redaction.h"
#include <algorithm>
#include <cctype>

namespace omniagent::core {

namespace {

bool is_secret_char(char c) {
    return std::isalnum(static_cast<unsigned char>(c)) || c == '-' || c == '_' || c == '.';
}

// Find a likely API key pattern: sk-, pk-, or 20+ char alphanumeric tokens
std::pair<size_t, size_t> find_secret(std::string_view text, size_t start) {
    // Look for sk- prefix
    size_t pos = text.find("sk-", start);
    if (pos != std::string::npos) {
        size_t end = pos + 3;
        while (end < text.size() && is_secret_char(text[end])) ++end;
        return {pos, end};
    }
    // Look for Bearer token
    pos = text.find("Bearer ", start);
    if (pos != std::string::npos) {
        size_t end = pos + 7;
        while (end < text.size() && is_secret_char(text[end]) && text[end] != ' ') ++end;
        return {pos, end};
    }
    return {text.size(), text.size()};
}

} // anonymous namespace

std::string redact(std::string_view text) {
    std::string result;
    result.reserve(text.size());
    size_t pos = 0;
    while (pos < text.size()) {
        auto [s, e] = find_secret(text, pos);
        if (s == text.size()) {
            result += text.substr(pos);
            break;
        }
        result += text.substr(pos, s - pos);
        size_t secret_len = e - s;
        if (secret_len > 8) {
            result += "REDACTED";
        } else {
            result += text.substr(s, secret_len);
        }
        pos = e;
    }
    return result;
}

std::string redact_key(std::string_view text, std::string_view key) {
    std::string result;
    result.reserve(text.size());
    size_t pos = 0;
    while (pos < text.size()) {
        size_t found = text.find(key, pos);
        if (found == std::string::npos) {
            result += text.substr(pos);
            break;
        }
        result += text.substr(pos, found - pos);
        result.append(key.size(), '*');
        pos = found + key.size();
    }
    return result;
}

bool contains_secret(std::string_view text) {
    auto [s, e] = find_secret(text, 0);
    return s != text.size() && (e - s) > 8;
}

} // namespace omniagent::core
