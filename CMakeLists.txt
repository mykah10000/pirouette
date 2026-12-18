# -----------------------------------------------------------------------------
# pirouette - a hand-coded, real-time 2D roguelike
# -----------------------------------------------------------------------------
cmake_minimum_required(VERSION 4.0)

project(pirouette
    VERSION 0.1.0
    DESCRIPTION "A real-time 2D roguelike"
    LANGUAGES CXX
)

# The Start-menu "Developer PowerShell for VS" targets 32-bit x86 by default.
# Fail early with a clear message instead of quietly building a 32-bit game.
if(MSVC AND CMAKE_SIZEOF_VOID_P EQUAL 4)
    message(FATAL_ERROR
        "32-bit MSVC compiler detected:\n  ${CMAKE_CXX_COMPILER}\n"
        "Open an x64 developer shell (-Arch amd64), delete the build/ folder, "
        "and configure again.")
endif()

# Write build/compile_commands.json so editors (VS Code, clangd) see the exact
# flags and include paths the compiler uses.
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Ninja is a single-config generator: the build type is picked at configure
# time. Default to Debug if you didn't pass -DCMAKE_BUILD_TYPE=...
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()

option(PIROUETTE_ENABLE_SANITIZERS "Enable sanitizers in Debug builds" ON)

# MSVC's default Debug runtime checks (/RTC1) can't be combined with
# AddressSanitizer, so switch them off when sanitizers are on.
if(MSVC AND PIROUETTE_ENABLE_SANITIZERS)
    set(CMAKE_MSVC_RUNTIME_CHECKS "")
endif()

# -----------------------------------------------------------------------------
# Dependencies
# -----------------------------------------------------------------------------
include(FetchContent)

# raylib's own build options: we only want the library.
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)

FetchContent_Declare(raylib
    GIT_REPOSITORY https://github.com/raysan5/raylib.git
    GIT_TAG        6.0
    GIT_SHALLOW    TRUE   # download just that tag, not the whole history
    SYSTEM                # treat raylib headers as system headers: no warnings from them
)
FetchContent_MakeAvailable(raylib)

# -----------------------------------------------------------------------------
# The game
# -----------------------------------------------------------------------------
add_executable(pirouette
    src/main.cpp
    src/entity.cpp
    src/map.cpp
    src/player.cpp
)

target_compile_features(pirouette PRIVATE cxx_std_20)
set_target_properties(pirouette PROPERTIES CXX_EXTENSIONS OFF)  # -std=c++20, not gnu++20

target_link_libraries(pirouette PRIVATE raylib)

if(MSVC)
    target_compile_options(pirouette PRIVATE /W4 /permissive- /utf-8)
else()
    target_compile_options(pirouette PRIVATE -Wall -Wextra -Wpedantic -Wshadow)
endif()

if(PIROUETTE_ENABLE_SANITIZERS)
    if(MSVC)
        # MSVC supports AddressSanitizer only (no UBSan).
        target_compile_options(pirouette PRIVATE $<$<CONFIG:Debug>:/fsanitize=address>)
        target_link_options(pirouette PRIVATE $<$<CONFIG:Debug>:/INCREMENTAL:NO>)

        # The ASan runtime is a DLL that sits next to cl.exe, which is only on
        # PATH inside a developer shell. Copy it next to the exe after each build
        # so the game also starts from VS Code, Explorer or a normal terminal.
        cmake_path(GET CMAKE_CXX_COMPILER PARENT_PATH PIROUETTE_MSVC_BIN_DIR)
        add_custom_command(TARGET pirouette POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                    "${PIROUETTE_MSVC_BIN_DIR}/clang_rt.asan_dynamic-x86_64.dll"
                    "$<TARGET_FILE_DIR:pirouette>"
            VERBATIM
        )
    elseif(NOT WIN32)
        # GCC / Clang on Linux and macOS: AddressSanitizer + UndefinedBehaviorSanitizer.
        set(PIROUETTE_SANITIZER_FLAGS -fsanitize=address,undefined -fno-omit-frame-pointer)
        target_compile_options(pirouette PRIVATE "$<$<CONFIG:Debug>:${PIROUETTE_SANITIZER_FLAGS}>")
        target_link_options(pirouette PRIVATE "$<$<CONFIG:Debug>:${PIROUETTE_SANITIZER_FLAGS}>")
    endif()
endif()
