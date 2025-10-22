#include <locale.h>
#include <ncurses.h>
#include <stdlib.h>
#include <time.h>

#include "../../brick_game/common/games.h"
#include "../../brick_game/common/types.h"
#include "../../brick_game/snake/controller/controller.h"

extern "C" {
#include "../../gui/cli/cli.h"
}

extern "C" int start_snake() {
  srand(time(NULL));
  setlocale(LC_ALL, "");

  initscr();
  noecho();
  curs_set(0);

  keypad(stdscr, TRUE);
  start_color();
  init_colors();

  s21::Controller snake_controller;

  GameInfo_t state = {};
  state = snake_controller.getGameState();

  while (state.pause != 5) {
    timeout(state.speed);
    int ch = getch();
    UserAction_t action = None;

    switch (ch) {
      case KEY_UP:
        action = Up;
        break;
      case KEY_DOWN:
        action = Down;
        break;
      case KEY_LEFT:
        action = Left;
        break;
      case KEY_RIGHT:
        action = Right;
        break;
      case 'p':
      case 'P':
        action = Pause;
        break;
      case 'q':
      case 'Q':
        action = Terminate;
        break;
      case 10:
        action = Start;
        break;
      case ' ':
        action = Action;
        break;
      default:
        action = None;
        break;
    }

    if (action != None) {
      snake_controller.userInput(action, false);
    }

    snake_controller.updateGame();

    state = snake_controller.getGameState();
    if (state.pause != 5) {
      clear();

      draw_field(state);
      draw_menu(&state, GAME_SNAKE);
      draw_state(&state);

      refresh();

      napms(50);
    }
  }

  endwin();
  return 0;
}