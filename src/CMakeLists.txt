cmake_minimum_required(VERSION 3.16)
project(BrickGame VERSION 1.0 LANGUAGES C CXX)

set(CMAKE_C_STANDARD 99)
set(CMAKE_CXX_STANDARD 17)

# После конфигурации сразу чистим всё кроме Makefile
add_custom_target(clean_after_cmake
    COMMAND find ${CMAKE_BINARY_DIR} -maxdepth 1 -type f ! -name "Makefile" ! -name "*.txt" -delete
    COMMAND find ${CMAKE_BINARY_DIR} -maxdepth 1 -type d ! -name "." ! -name ".." ! -name "CMakeFiles" -exec rm -rf {} + 2>/dev/null || true
    COMMENT "Cleaning after cmake configuration"
)

# Библиотеки
find_package(PkgConfig REQUIRED)
pkg_check_modules(NCURSES REQUIRED ncurses)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)
find_package(Qt6 COMPONENTS Core Widgets Gui REQUIRED)

# Общие include
include_directories(
    ${CMAKE_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}/brick_game/common
    ${CMAKE_SOURCE_DIR}/brick_game/tetris/game
    ${CMAKE_SOURCE_DIR}/brick_game/snake
    ${CMAKE_SOURCE_DIR}/brick_game/snake/controller
    ${CMAKE_SOURCE_DIR}/brick_game/snake/model
    ${CMAKE_SOURCE_DIR}/gui/cli
    ${NCURSES_INCLUDE_DIRS}
)

# CLI ИНТЕРФЕЙС - игры с ncurses
add_executable(cli_brick_game
    gui/cli/cli_menu.c
    gui/cli/cli.c
    brick_game/snake/main_snake.cpp
    brick_game/snake/controller/controller.cpp
    brick_game/snake/model/model.cpp
    brick_game/tetris/game/main_tetris.c
    brick_game/tetris/game/tetris_core.c
    brick_game/tetris/game/game_logic.c
)
target_link_libraries(cli_brick_game ${NCURSES_LIBRARIES})

# DESKTOP ИНТЕРФЕЙС - игры с Qt
add_executable(desktop_brick_game
    gui/desktop/desktop_menu.cpp
    gui/desktop/game_adapter.cpp
    gui/desktop/snake_adapter.cpp
    gui/desktop/tetris_adapter.cpp
    gui/desktop/view.cpp
    brick_game/snake/controller/controller.cpp
    brick_game/snake/model/model.cpp
    brick_game/tetris/game/tetris_core.c
    brick_game/tetris/game/game_logic.c
)
target_link_libraries(desktop_brick_game Qt6::Core Qt6::Widgets Qt6::Gui)

# Очистка после сборки
add_custom_target(clean_after_build
    COMMAND find ${CMAKE_BINARY_DIR} -name "*_autogen" -type d -exec rm -rf {} + 2>/dev/null || true
    COMMAND find ${CMAKE_BINARY_DIR} -name "*.o" -delete
    COMMAND find ${CMAKE_BINARY_DIR} -name "CMakeCache.txt" -delete
    COMMAND find ${CMAKE_BINARY_DIR} -name "cmake_install.cmake" -delete
    COMMAND find ${CMAKE_BINARY_DIR} -name "*.cmake" -delete
    COMMENT "Cleaning after build"
)

# Основные цели с очисткой
add_custom_target(build-all
    COMMAND ${CMAKE_MAKE_PROGRAM} cli_brick_game desktop_brick_game
    COMMAND ${CMAKE_MAKE_PROGRAM} clean_after_build
    COMMENT "Building both versions and cleaning"
)

add_custom_target(build-cli
    COMMAND ${CMAKE_MAKE_PROGRAM} cli_brick_game
    COMMAND ${CMAKE_MAKE_PROGRAM} clean_after_build
    COMMENT "Building CLI version and cleaning"
)

add_custom_target(build-desktop
    COMMAND ${CMAKE_MAKE_PROGRAM} desktop_brick_game
    COMMAND ${CMAKE_MAKE_PROGRAM} clean_after_build
    COMMENT "Building desktop version and cleaning"
)

# Ручная очистка
add_custom_target(clean-all
    COMMAND find ${CMAKE_BINARY_DIR} -name "*_autogen" -type d -exec rm -rf {} + 2>/dev/null || true
    COMMAND find ${CMAKE_BINARY_DIR} -name "*.o" -delete
    COMMAND find ${CMAKE_BINARY_DIR} -name "CMakeCache.txt" -delete
    COMMAND find ${CMAKE_BINARY_DIR} -name "cmake_install.cmake" -delete
    COMMAND find ${CMAKE_BINARY_DIR} -name "*.cmake" -delete
    COMMAND find ${CMAKE_BINARY_DIR} -name "*.hsc" -delete
    COMMAND find ${CMAKE_BINARY_DIR} -name "*.gcno" -delete
    COMMAND find ${CMAKE_BINARY_DIR} -name "*.gcda" -delete
    COMMENT "Cleaning all build artifacts"
)

# После конфигурации CMake запускаем очистку
execute_process(COMMAND ${CMAKE_MAKE_PROGRAM} clean_after_cmake)