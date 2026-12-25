#include "agent/memory.h"
#include "core/logging.h"
#include <ctime>
#include <fstream>
#include <nlohmann/json.hpp>

namespace omniagent::agent {

Memory& Memory::instance() {
    static Memory m;
    return m;
}

Memory::~Memory() {
    if (db_) sqlite3_close(db_);
}

bool Memory::open(std::string_view db_path) {
    int rc = sqlite3_open(std::string(db_path).c_str(), &db_);
    if (rc != SQLITE_OK) {
        core::Logging::logger()->error("Failed to open memory database: {}", sqlite3_errmsg(db_));
        return false;
    }
    const char* sql = R"(
        CREATE TABLE IF NOT EXISTS conversations (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            conversation_id TEXT NOT NULL,
            role TEXT NOT NULL,
            content TEXT NOT NULL,
            timestamp TEXT NOT NULL
        );
    )";
    char* err = nullptr;
    rc = sqlite3_exec(db_, sql, nullptr, nullptr, &err);
    if (rc != SQLITE_OK) {
        core::Logging::logger()->error("Failed to create conversations table: {}", err ? err : "unknown");
        sqlite3_free(err);
        return false;
    }
    return true;
}

void Memory::add_entry(std::string_view conversation_id,
                        std::string_view role,
                        std::string_view content) {
    if (!db_) return;
    const char* sql = "INSERT INTO conversations (conversation_id, role, content, timestamp) VALUES (?, ?, ?, ?);";
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db_, sql, -1, &stmt, nullptr);
    sqlite3_bind_text(stmt, 1, std::string(conversation_id).c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, std::string(role).c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 3, std::string(content).c_str(), -1, SQLITE_TRANSIENT);
    auto now = std::time(nullptr);
    auto tm = std::gmtime(&now);
    char ts[32];
    std::strftime(ts, sizeof(ts), "%Y-%m-%dT%H:%M:%SZ", tm);
    sqlite3_bind_text(stmt, 4, ts, -1, SQLITE_TRANSIENT);
    sqlite3_step(stmt);
    sqlite3_finalize(stmt);
}

std::vector<ConversationEntry> Memory::get_history(std::string_view conversation_id,
                                                    int limit) {
    std::vector<ConversationEntry> result;
    if (!db_) return result;
    const char* sql = "SELECT id, conversation_id, role, content, timestamp FROM conversations WHERE conversation_id = ? ORDER BY id DESC LIMIT ?;";
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db_, sql, -1, &stmt, nullptr);
    sqlite3_bind_text(stmt, 1, std::string(conversation_id).c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 2, limit);
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        ConversationEntry e;
        e.id = sqlite3_column_int64(stmt, 0);
        e.conversation_id = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
        e.role = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));
        e.content = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3));
        e.timestamp = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 4));
        result.push_back(std::move(e));
    }
    sqlite3_finalize(stmt);
    return result;
}

void Memory::clear(std::string_view conversation_id) {
    if (!db_) return;
    const char* sql = "DELETE FROM conversations WHERE conversation_id = ?;";
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db_, sql, -1, &stmt, nullptr);
    sqlite3_bind_text(stmt, 1, std::string(conversation_id).c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_step(stmt);
    sqlite3_finalize(stmt);
}

bool Memory::export_markdown(std::string_view conversation_id, std::string_view out_path) {
    auto entries = get_history(conversation_id, 1000);
    std::ofstream f{std::string(out_path)};
    if (!f) return false;
    for (auto it = entries.rbegin(); it != entries.rend(); ++it) {
        f << "## " << it->role << "\n\n" << it->content << "\n\n";
    }
    return true;
}

bool Memory::export_json(std::string_view conversation_id, std::string_view out_path) {
    auto entries = get_history(conversation_id, 1000);
    nlohmann::json arr = nlohmann::json::array();
    for (auto& e : entries) {
        arr.push_back({{"id", e.id}, {"conversation_id", e.conversation_id},
                       {"role", e.role}, {"content", e.content}, {"timestamp", e.timestamp}});
    }
    std::ofstream f{std::string(out_path)};
    if (!f) return false;
    f << arr.dump(2);
    return true;
}

} // namespace omniagent::agent
