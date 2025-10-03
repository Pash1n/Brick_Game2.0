#include "model.h"

#include <random>

Model::Model() : direction(Up), snakeLen(4) {
  snake[0] = Point(16, 5);
  snake[1] = Point(17, 5);
  snake[2] = Point(18, 5);
  snake[3] = Point(19, 5);
  apple = Point(4, 4);
}

void Model::moveSnake() {
  Point headSnake = snake[0];
  if (direction == Up) headSnake.x--;
  if (direction == Down) headSnake.x++;
  if (direction == Left) headSnake.y--;
  if (direction == Right) headSnake.y++;
  for (int i = snakeLen - 1; i > 0; --i) {
    snake[i] = snake[i - 1];
  }
  snake[0] = headSnake;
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

void Model::userInput(UserAction_t action, bool hold) {
  printf("Key pressed: %d\n", action);  // Отладочный вывод

  if (action == Up || action == Down || action == Left || action == Right) {
    direction = action;
    printf("Direction changed to: %d\n", direction);  // Отладочный вывод
  }
}