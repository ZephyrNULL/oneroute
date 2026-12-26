#pragma once

#include "core/types.h"
#include <sqlite3.h>
#include <string>
#include <vector>
#include <memory>

namespace omniagent::agent {

struct ConversationEntry {
    int64_t id = 0;
    std::string conversation_id;
    std::string role;
    std::string content;
    std::string timestamp;
};

class Memory {
public:
    static Memory& instance();

    bool open(std::string_view db_path);
    void add_entry(std::string_view conversation_id,
                   std::string_view role,
                   std::string_view content);
    std::vector<ConversationEntry> get_history(std::string_view conversation_id,
                                                int limit = 50);
    void clear(std::string_view conversation_id);
    bool export_markdown(std::string_view conversation_id, std::string_view out_path);
    bool export_json(std::string_view conversation_id, std::string_view out_path);

private:
    Memory() = default;
    ~Memory();
    Memory(const Memory&) = delete;
    Memory& operator=(const Memory&) = delete;

    sqlite3* db_ = nullptr;
};

} // namespace omniagent::agent
