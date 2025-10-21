#include "game_logic.h"

#include "tetris_core.h"

UserAction_t get_user_action(int key) {
  switch (key) {
    case KEY_LEFT:
      return Left;
    case KEY_RIGHT:
      return Right;
    case KEY_UP:
      return Up;
    case KEY_DOWN:
      return Down;
    case ' ':
      return Action;
    case 'p':
    case 'P':
      return Pause;
    case 'q':
    case 'Q':
      return Terminate;
    case '\n':
    case '\r':
      return Start;
    case 's':
    default:
      return None;
  }
}
