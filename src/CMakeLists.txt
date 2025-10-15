cmake_minimum_required(VERSION 3.16)
project(BrickGame VERSION 1.0 LANGUAGES C CXX)

set(CMAKE_C_STANDARD 99)
set(CMAKE_CXX_STANDARD 17)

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
add_executable(destop_brick_game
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
target_link_libraries(destop_brick_game Qt6::Core Qt6::Widgets Qt6::Gui)