#ifndef MODEL_H
#define MODEL_H

#include "../common/types.h"

class Model {
  static const int FIELD_WIDTH = 10;
  static const int FIELD_HEIGHT = 20;

 private:
  GameInfo_t gameState_;
  Point snake[FIELD_WIDTH * FIELD_HEIGHT];
  int snakeLen;
  UserAction_t direction;
  Point apple;

 public:
  Model();
  ~Model();
  void userInput(UserAction_t action, bool hold);
  GameInfo_t& getGameState();
  void updateField();
  void moveSnake();
  bool checkAppleCollision();
  void checkWallCollision();
  void increaseSpeed();
  void spawnApple();
};

#endif
