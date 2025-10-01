#include "model.h"

#include <random>

Model::Model() : direction(UP), snakeLen(4) {
  snake[0] = Point(16, 5);
  snake[1] = Point(17, 5);
  snake[2] = Point(18, 5);
  snake[3] = Point(19, 5);
  apple = Point(4, 4);
}
GameInfo_t Model::updateCurrentState() {
  GameInfo_t state = {0};
  state.field = new int*[FIELD_HEIGHT]();
  for (int i = 0; i < FIELD_HEIGHT; ++i) {
    state.field[i] = new int[FIELD_WIDTH]();
  }
  for (int i = 0; i < snakeLen; ++i) {
    state.field[snake[i].x][snake[i].y] = 1;
  }
  state.field[apple.y][apple.x] = 2;

  return state;
}