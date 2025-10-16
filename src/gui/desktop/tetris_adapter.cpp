#include "tetris_adapter.h"

extern "C" {
extern int figure[4][4];
extern int hor;
extern int ver;
extern GameInfo_t game;
}

static int display_field[20][10];

TetrisAdapter::TetrisAdapter() { init_game(); }

void TetrisAdapter::userInput(UserAction_t action, bool hold) {
  ::userInput(action, hold);
}
GameInfo_t TetrisAdapter::getGameState() {
  GameInfo_t state = ::updateCurrentState();

  for (int y = 0; y < 20; y++) {
    for (int x = 0; x < 10; x++) {
      display_field[y][x] = state.field[y][x];
    }
  }

  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      if (figure[i][j]) {
        int x = hor + j;
        int y = ver + i;
        if (x >= 0 && x < 10 && y >= 0 && y < 20) {
          display_field[y][x] = figure[i][j];
        }
      }
    }
  }

  static int* field_ptrs[20];
  for (int i = 0; i < 20; i++) {
    field_ptrs[i] = display_field[i];
  }

  state.field = field_ptrs;

  return state;
}

void TetrisAdapter::updateGame() {
  ::updateCurrentState();  // ← возможно это нужно!
}