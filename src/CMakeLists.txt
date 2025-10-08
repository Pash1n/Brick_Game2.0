cmake_minimum_required(VERSION 3.16)
project(SnakeGame)

# Настройки компилятора
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Найти Qt6
find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets Test)  # 👈 Добавил Test для unit-тестов

# Включить дополнительные модули Qt
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# Исходные файлы основной программы
set(SOURCES
    main.cpp
    brick_game/snake/view/view.cpp
    brick_game/snake/controller/controller.cpp
    brick_game/snake/model/model.cpp
)

set(HEADERS
    brick_game/snake/view/view.h
    brick_game/snake/controller/controller.h
    brick_game/snake/model/model.h
    brick_game/snake/common/types.h
)

# Основная цель - игра
add_executable(snake_game ${SOURCES} ${HEADERS})
target_link_libraries(snake_game Qt6::Core Qt6::Gui Qt6::Widgets)
target_include_directories(snake_game PRIVATE 
    .
    brick_game/snake
    brick_game/snake/view
    brick_game/snake/controller  
    brick_game/snake/model
    brick_game/snake/common
)

# 👇 УСТАНОВКА
install(TARGETS snake_game
    RUNTIME DESTINATION bin
    BUNDLE DESTINATION bin
)

install(DIRECTORY brick_game/snake/
    DESTINATION include/snake
    FILES_MATCHING PATTERN "*.h"
)

# 👇 ТЕСТЫ (если есть тесты)
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tests")
    enable_testing()
    
    # Поиск Google Test
    find_package(GTest REQUIRED)
    
    # Тестовые файлы
    set(TEST_SOURCES
        tests/test_model.cpp
        tests/test_controller.cpp
    )
    
    add_executable(snake_tests ${TEST_SOURCES})
    target_link_libraries(snake_tests GTest::gtest GTest::gtest_main Qt6::Test)
    target_include_directories(snake_tests PRIVATE . brick_game/snake)
    
    add_test(NAME snake_tests COMMAND snake_tests)
endif()

# 👇 VALGRIND
find_program(VALGRIND_EXECUTABLE valgrind)
if(VALGRIND_EXECUTABLE)
    add_custom_target(valgrind
        COMMAND ${VALGRIND_EXECUTABLE} 
                --leak-check=full 
                --track-origins=yes 
                --error-exitcode=1 
                ./snake_game
        DEPENDS snake_game
        WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
    )
endif()

# 👇 ПОКРЫТИЕ КОДА (gcov/lcov)
find_program(GCOV_EXECUTABLE gcov)
find_program(LCOV_EXECUTABLE lcov)
find_program(GENHTML_EXECUTABLE genhtml)

if(GCOV_EXECUTABLE AND LCOV_EXECUTABLE AND GENHTML_EXECUTABLE)
    add_custom_target(coverage
        # Инициализация lcov
        COMMAND ${LCOV_EXECUTABLE} --directory . --zerocounters
        COMMAND ${LCOV_EXECUTABLE} --directory . --capture --initial --output-file coverage_base.info
        
        # Запуск тестов
        COMMAND ./snake_tests || true
        
        # Сбор данных покрытия
        COMMAND ${LCOV_EXECUTABLE} --directory . --capture --output-file coverage_test.info
        COMMAND ${LCOV_EXECUTABLE} --add-tracefile coverage_base.info --add-tracefile coverage_test.info --output-file coverage_total.info
        
        # Генерация HTML отчета
        COMMAND ${GENHTML_EXECUTABLE} coverage_total.info --output-directory coverage_report
        COMMAND echo "Coverage report generated: coverage_report/index.html"
        
        DEPENDS snake_tests
        WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
    )
endif()

# 👇 ДОПОЛНИТЕЛЬНЫЕ ЦЕЛИ
add_custom_target(clean-all
    COMMAND ${CMAKE_COMMAND} --build ${CMAKE_BINARY_DIR} --target clean
    COMMAND ${CMAKE_COMMAND} -E remove_directory coverage_report
    COMMAND ${CMAKE_COMMAND} -E remove -f *.info
    COMMENT "Cleaning all build artifacts and coverage reports"
)

add_custom_target(run
    COMMAND ./snake_game
    DEPENDS snake_game
    WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
    COMMENT "Running the game"
)

add_custom_target(build-debug
    COMMAND ${CMAKE_COMMAND} -DCMAKE_BUILD_TYPE=Debug ${CMAKE_SOURCE_DIR}
    COMMAND ${CMAKE_COMMAND} --build ${CMAKE_BINARY_DIR}
    COMMENT "Building in debug mode"
)

# 👇 CPACK ДЛЯ СОЗДАНИЯ ПАКЕТОВ
set(CPACK_PACKAGE_NAME "SnakeGame")
set(CPACK_PACKAGE_VERSION "1.0.0")
set(CPACK_PACKAGE_DESCRIPTION "Classic Snake Game")
include(CPack)