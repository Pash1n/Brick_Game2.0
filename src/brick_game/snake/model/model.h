#ifndef MODEL_H
#define MODEL_H

#include "../common/types.h"

class Model {
  static const int FIELD_WIDTH = 10;
  static const int FIELD_HEIGHT = 20;

 private:
  Point snake[FIELD_WIDTH * FIELD_HEIGHT];
  int snakeLen;
  Direction direction;
  Point apple;

 public:
  Model();
  void userInput(UserAction_t action, bool hold);
  GameInfo_t updateCurrentState();
  void moveSnake() {
    Point headSnake = snake[0];
    if (direction = UP) headSnake.x--;
    if (direction = DOWN) headSnake.x++;
    if (direction = LEFT) headSnake.y--;
    if (direction = RIGHT) headSnake.y++;
    for (int i = snakeLen - 1; i > 0; ++i) {
      snake[i] = snake[i - 1];
    }
  }
};

#endif
