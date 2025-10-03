#ifndef MODEL_H
#define MODEL_H

#include "../common/types.h"

class Model {
  static const int FIELD_WIDTH = 10;
  static const int FIELD_HEIGHT = 20;

 private:
  Point snake[FIELD_WIDTH * FIELD_HEIGHT];
  int snakeLen;
  UserAction_t direction;
  Point apple;

 public:
  Model();
  void userInput(UserAction_t action, bool hold);
  GameInfo_t updateCurrentState();
  void moveSnake();
};

#endif
