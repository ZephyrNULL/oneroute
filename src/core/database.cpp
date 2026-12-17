#include "core/database.h"
#include "core/logging.h"

namespace omniagent::core {

Database& Database::instance() {
    static Database db;
    return db;
}

Database::~Database() { close(); }

bool Database::open(std::string_view path) {
    int rc = sqlite3_open(std::string(path).c_str(), &db_);
    if (rc != SQLITE_OK) {
        core::Logging::logger()->error("Failed to open database: {}", sqlite3_errmsg(db_));
        sqlite3_close(db_);
        db_ = nullptr;
        return false;
    }
    // Enable WAL mode for better concurrent access
    execute("PRAGMA journal_mode=WAL;");
    execute("PRAGMA synchronous=NORMAL;");
    execute("PRAGMA foreign_keys=ON;");
    return true;
}

void Database::close() {
    if (db_) {
        sqlite3_close(db_);
        db_ = nullptr;
    }
}

bool Database::execute(std::string_view sql) {
    char* errmsg = nullptr;
    int rc = sqlite3_exec(db_, std::string(sql).c_str(), nullptr, nullptr, &errmsg);
    if (rc != SQLITE_OK) {
        core::Logging::logger()->error("SQL error: {}", errmsg ? errmsg : "unknown");
        sqlite3_free(errmsg);
        return false;
    }
    return true;
}

bool Database::execute(std::string_view sql, sqlite3_callback cb, void* user_data) {
    char* errmsg = nullptr;
    int rc = sqlite3_exec(db_, std::string(sql).c_str(), cb, user_data, &errmsg);
    if (rc != SQLITE_OK) {
        core::Logging::logger()->error("SQL error: {}", errmsg ? errmsg : "unknown");
        sqlite3_free(errmsg);
        return false;
    }
    return true;
}

} // namespace omniagent::core
