add_executable(snake_cli
    gui/cli/main_snake.cpp
    gui/cli/cli.c
    brick_game/snake/controller/controller.cpp
    brick_game/snake/model/model.cpp
)

target_link_libraries(snake_cli ncurses)