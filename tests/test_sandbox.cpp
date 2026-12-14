#include <catch2/catch_all.hpp>
#include <agent/tools/file_tool.h>
#include <string>

using namespace omniagent::agent;

TEST_CASE("File tool sandbox blocks traversal", "[sandbox]") {
    FileTool tool("/workspace");
    REQUIRE(tool.is_path_safe("README.md") == true);
    REQUIRE(tool.is_path_safe("subdir/file.txt") == true);
    REQUIRE(tool.is_path_safe("../etc/passwd") == false);
    REQUIRE(tool.is_path_safe("../../../etc/shadow") == false);
    REQUIRE(tool.is_path_safe("/etc/passwd") == false);
}
