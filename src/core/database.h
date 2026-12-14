#pragma once

#include <string>
#include <string_view>
#include <memory>
#include <sqlite3.h>

namespace omniagent::core {

class Database {
public:
    static Database& instance();

    bool open(std::string_view path);
    void close();
    sqlite3* handle() const { return db_; }

    bool execute(std::string_view sql);
    bool execute(std::string_view sql, sqlite3_callback cb, void* user_data);

private:
    Database() = default;
    ~Database();
    Database(const Database&) = delete;
    Database& operator=(const Database&) = delete;

    sqlite3* db_ = nullptr;
};

} // namespace omniagent::core
