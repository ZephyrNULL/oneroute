cmake_minimum_required(VERSION 3.24 FATAL_ERROR)

project(omniagent
    VERSION 0.1.0
    LANGUAGES CXX
)

set(PROJECT_DESCRIPTION "OmniAgent - Native desktop AI agent workspace and universal AI gateway/router")
set(PROJECT_HOMEPAGE_URL "https://github.com/omniagent/omniagent")

# ---------------------------------------------------------------------------
# C++20 requirement
# ---------------------------------------------------------------------------
# Newer MSVC (VS 2026) emits additional warnings; allow opting out of /WX.
option(OMNI_WARNINGS_AS_ERRORS "Treat compiler warnings as errors" OFF)

# Match vcpkg's spdlog compiled-library build across all targets.
add_compile_definitions(SPDLOG_COMPILED_LIB SPDLOG_SHARED_LIB SPDLOG_FMT_EXTERNAL)

if(CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
    set(CMAKE_CXX_STANDARD 20)
    set(CMAKE_CXX_STANDARD_REQUIRED ON)
    set(CMAKE_CXX_EXTENSIONS OFF)
    if(OMNI_WARNINGS_AS_ERRORS)
        add_compile_options(/W4 /WX /utf-8 /GS /guard:cf /D_CRT_SECURE_NO_WARNINGS)
    else()
        add_compile_options(/W4 /utf-8 /GS /guard:cf /D_CRT_SECURE_NO_WARNINGS)
    endif()
    # Hardening flags for MSVC release builds
    if(CMAKE_BUILD_TYPE STREQUAL "Release" OR CMAKE_BUILD_TYPE STREQUAL "RelWithDebInfo")
        add_compile_options(/DYNAMICBASE /NXCOMPAT /HIGHENTROPYVA)
    endif()
else()
    set(CMAKE_CXX_STANDARD 20)
    set(CMAKE_CXX_STANDARD_REQUIRED ON)
    set(CMAKE_CXX_EXTENSIONS OFF)
    add_compile_options(
        -Wall -Wextra -Wpedantic
        -fstack-protector-strong -D_FORTIFY_SOURCE=2
        -fPIE -pie
    )
    add_link_options(-pie -Wl,-z,relro,-z,now)
endif()

# ---------------------------------------------------------------------------
# Output directories
# ---------------------------------------------------------------------------
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

# ---------------------------------------------------------------------------
# vcpkg toolchain integration
# ---------------------------------------------------------------------------
# When using vcpkg in manifest mode, CMAKE_TOOLCHAIN_FILE points at
# vcpkg/scripts/buildsystems/vcpkg.cmake. Packages declared in vcpkg.json are
# installed automatically. Do NOT call find_package() for vcpkg-provided
# libraries here; they are imported targets via find_package(<package>) below
# once the toolchain has populated the package config.

# ---------------------------------------------------------------------------
# Find dependencies (provided by vcpkg manifest mode)
# ---------------------------------------------------------------------------
find_package(imgui REQUIRED)
find_package(implot REQUIRED)
find_package(Curl REQUIRED)
find_package(httplib CONFIG REQUIRED)
find_package(OpenSSL REQUIRED)
find_package(nlohmann_json REQUIRED)
find_package(SQLite3 REQUIRED)
find_package(spdlog REQUIRED)
find_package(Catch2 REQUIRED)

# ---------------------------------------------------------------------------
# Include directories
# ---------------------------------------------------------------------------
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/src)

# ---------------------------------------------------------------------------
# Compiler definitions
# ---------------------------------------------------------------------------
# add_compile_definitions()

# ---------------------------------------------------------------------------
# Source file lists
# ---------------------------------------------------------------------------
set(APP_SOURCES
    src/app/main.cpp
    src/app/window.cpp
    src/app/lifecycle.cpp
)

set(UI_SOURCES
    src/ui/main_window.cpp
    src/ui/imgui_backend.cpp
    src/ui/app_state.cpp
    src/ui/panels/agent_trace_panel.cpp
    src/ui/panels/chat_panel.cpp
    src/ui/panels/providers_panel.cpp
    src/ui/panels/routing_panel.cpp
    src/ui/panels/models_panel.cpp
    src/ui/panels/usage_panel.cpp
    src/ui/panels/tools_panel.cpp
    src/ui/panels/logs_panel.cpp
    src/ui/panels/settings_panel.cpp
    src/ui/widgets/toasts.cpp
    src/ui/widgets/command_palette.cpp
    src/ui/theme.cpp
)

set(CORE_SOURCES
    src/core/config.cpp
    src/core/logging.cpp
    src/core/database.cpp
    src/core/secrets.cpp
    src/core/redaction.cpp
)

set(PROVIDERS_SOURCES
    src/providers/registry.cpp
    src/providers/provider.cpp
    src/providers/health.cpp
    src/providers/adapters/openai_compatible.cpp
    src/providers/adapters/anthropic.cpp
    src/providers/adapters/gemini.cpp
    src/providers/adapters/cohere.cpp
    src/providers/adapters/ollama.cpp
    src/providers/adapters/azure.cpp
    src/providers/adapters/bedrock.cpp
    src/providers/adapters/custom.cpp
)

set(ROUTER_SOURCES
    src/router/router.cpp
    src/router/strategy.cpp
    src/router/failover.cpp
    src/router/scoring.cpp
    src/router/circuit_breaker.cpp
    src/router/key_rotation.cpp
    src/router/health_tracker.cpp
)

set(AGENT_SOURCES
    src/agent/loop.cpp
    src/agent/tool.cpp
    src/agent/tools/file_tool.cpp
    src/agent/tools/shell_tool.cpp
    src/agent/tools/http_tool.cpp
    src/agent/tools/calc_tool.cpp
    src/agent/tools/clipboard_tool.cpp
    src/agent/mcp/client.cpp
    src/agent/memory.cpp
)

set(SERVER_SOURCES
    src/server/openai_gateway.cpp
)

# ---------------------------------------------------------------------------
# Libraries
# ---------------------------------------------------------------------------
add_library(omniagent_core STATIC ${CORE_SOURCES})
target_link_libraries(omniagent_core PRIVATE
    spdlog::spdlog
    SQLite::SQLite3
    nlohmann_json::nlohmann_json
)

add_library(omniagent_providers STATIC ${PROVIDERS_SOURCES})
target_link_libraries(omniagent_providers PRIVATE
    omniagent_core
    CURL::libcurl
    OpenSSL::SSL
    OpenSSL::Crypto
    nlohmann_json::nlohmann_json
)

add_library(omniagent_router STATIC ${ROUTER_SOURCES})
target_link_libraries(omniagent_router PRIVATE
    omniagent_providers
    nlohmann_json::nlohmann_json
)

add_library(omniagent_agent STATIC ${AGENT_SOURCES})
target_link_libraries(omniagent_agent PRIVATE
    omniagent_router
    omniagent_providers
    CURL::libcurl
    SQLite::SQLite3
    nlohmann_json::nlohmann_json
)

add_library(omniagent_server STATIC ${SERVER_SOURCES})
target_link_libraries(omniagent_server PRIVATE
    omniagent_router
    omniagent_providers
    httplib::httplib
    OpenSSL::SSL
    OpenSSL::Crypto
    nlohmann_json::nlohmann_json
)

add_library(omniagent_ui STATIC ${UI_SOURCES})
target_link_libraries(omniagent_ui PRIVATE
    omniagent_agent
    omniagent_server
    imgui::imgui
    implot::implot
    glfw
    nlohmann_json::nlohmann_json
)

# ---------------------------------------------------------------------------
# Executable
# ---------------------------------------------------------------------------
add_executable(omniagent ${APP_SOURCES})
target_link_libraries(omniagent PRIVATE
    omniagent_ui
    imgui::imgui
    implot::implot
    glfw
    opengl32
    CURL::libcurl
)

if(MSVC)
    target_link_options(omniagent PRIVATE /SUBSYSTEM:CONSOLE)
endif()

# ---------------------------------------------------------------------------
# Tests (Catch2)
# ---------------------------------------------------------------------------
enable_testing()
set(TEST_SOURCES
    tests/test_registry.cpp
    tests/test_scoring.cpp
    tests/test_failover.cpp
    tests/test_circuit_breaker.cpp
    tests/test_sandbox.cpp
    tests/test_adapters.cpp
)
add_executable(omniagent_tests ${TEST_SOURCES})
target_link_libraries(omniagent_tests PRIVATE
    omniagent_core
    omniagent_providers
    omniagent_router
    omniagent_agent
    Catch2::Catch2WithMain
    nlohmann_json::nlohmann_json
)
add_test(NAME omniagent_tests COMMAND omniagent_tests)

# ---------------------------------------------------------------------------
# Install
# ---------------------------------------------------------------------------
install(TARGETS omniagent RUNTIME DESTINATION bin)
install(TARGETS omniagent_core omniagent_providers omniagent_router omniagent_agent omniagent_server omniagent_ui
    ARCHIVE DESTINATION lib)

# ---------------------------------------------------------------------------
# Provider registry data (install alongside executable)
# ---------------------------------------------------------------------------
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/providers")
    install(DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/providers"
        DESTINATION share/omniagent/providers
        FILES_MATCHING PATTERN "*.json")
endif()
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/config")
    install(DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/config"
        DESTINATION share/omniagent/config
        FILES_MATCHING PATTERN "*.json")
endif()

