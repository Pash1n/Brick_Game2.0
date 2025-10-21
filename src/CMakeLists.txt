cmake_minimum_required(VERSION 3.16)
project(BrickGame VERSION 2.0 LANGUAGES C CXX)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)

# Coverage флаги
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fprofile-arcs -ftest-coverage")
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -fprofile-arcs -ftest-coverage")

# Поиск библиотек
find_package(PkgConfig REQUIRED)
pkg_check_modules(NCURSES REQUIRED ncurses)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)
find_package(Qt6 COMPONENTS Core Widgets Gui REQUIRED)

find_package(GTest REQUIRED)

# Пути установки
if(NOT CMAKE_INSTALL_PREFIX_INITIALIZED_TO_DEFAULT)
    set(CMAKE_INSTALL_PREFIX "/opt/brick_game" CACHE PATH "Installation directory" FORCE)
endif()

# Include директории
include_directories(
    ${CMAKE_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}/brick_game/common
    ${CMAKE_SOURCE_DIR}/brick_game/tetris/game
    ${CMAKE_SOURCE_DIR}/brick_game/snake
    ${CMAKE_SOURCE_DIR}/brick_game/snake/controller
    ${CMAKE_SOURCE_DIR}/brick_game/snake/model
    ${CMAKE_SOURCE_DIR}/gui/cli
    ${NCURSES_INCLUDE_DIRS}
    ${GTEST_INCLUDE_DIRS}
)

# CLI версия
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

# Desktop версия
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

# Тесты
add_executable(test_snake
    brick_game/tests/tests.cpp
    brick_game/snake/controller/controller.cpp
    brick_game/snake/model/model.cpp
)
target_link_libraries(test_snake GTest::gtest GTest::gtest_main m)

# INSTALL
install(TARGETS cli_brick_game desktop_brick_game test_snake
    RUNTIME DESTINATION bin
)

install(DIRECTORY ${CMAKE_SOURCE_DIR}/
    DESTINATION share/brick_game
    PATTERN "build" EXCLUDE
    PATTERN "*.hsc" EXCLUDE
    PATTERN "*.o" EXCLUDE
    PATTERN ".git" EXCLUDE
)

# DVI
add_custom_target(dvi
    COMMAND doxygen ${CMAKE_SOURCE_DIR}/Doxyfile 2>/dev/null || echo "Install doxygen for docs"
    COMMENT "Generate documentation"
)

# COVERAGE - ПРОСТАЯ И РАБОЧАЯ
add_custom_target(coverage
    COMMAND echo "Running tests..."
    COMMAND ./test_snake
    COMMAND echo "Generating coverage report..."
    COMMAND lcov --ignore-errors mismatch,empty,negative --capture --directory . --output-file coverage.info || true
    COMMAND lcov --ignore-errors mismatch,empty,negative --remove coverage.info '*/usr/*' '*/tests/*' '*/moc_*' '*/qrc_*' '*/autogen/*' --output-file coverage.info || true
    COMMAND genhtml coverage.info --output-directory coverage_report || true
    COMMAND echo "Coverage report: coverage_report/index.html"
    WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
    DEPENDS test_snake
    COMMENT "Generate coverage report"
)

# CLEAN
add_custom_target(clean-all
    COMMAND rm -rf *.o *.hsc *.gcno *.gcda coverage.info coverage_report
    COMMAND rm -rf *_autogen CMakeCache.txt CMakeFiles cmake_install.cmake Makefile *.cmake
    WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
    COMMENT "Clean build files"
)

# Псевдоцели
add_custom_target(cli DEPENDS cli_brick_game)
add_custom_target(desktop DEPENDS desktop_brick_game)
add_custom_target(test DEPENDS test_snake)

add_custom_target(run-tests
    COMMAND ./test_snake
    WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
    DEPENDS test_snake
    COMMENT "Run tests"
)

# INFO
add_custom_target(info
    COMMAND echo "=== Targets ==="
    COMMAND echo "cli       - Build CLI version"
    COMMAND echo "desktop   - Build desktop version" 
    COMMAND echo "test      - Build tests"
    COMMAND echo "run-tests - Run tests"
    COMMAND echo "coverage  - Generate coverage report"
    COMMAND echo "install   - Install to ${CMAKE_INSTALL_PREFIX}"
    COMMAND echo "dvi       - Generate documentation"
    COMMAND echo "clean-all - Clean build files"
    COMMENT "Available targets"
)