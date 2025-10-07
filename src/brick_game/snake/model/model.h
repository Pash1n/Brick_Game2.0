#ifndef MODEL_H
#define MODEL_H

#include "../common/types.h"

class Model {
  static const int FIELD_WIDTH = 10;
  static const int FIELD_HEIGHT = 20;

 private:
  void init_game();
  GameInfo_t gameState_;
  Point snake[FIELD_WIDTH * FIELD_HEIGHT];
  int snakeLen;
  UserAction_t direction;
  UserAction_t nextDirection;
  Point apple;

 public:
  Model();
  ~Model();
  void userInput(UserAction_t action, bool hold);
  GameInfo_t& getGameState();
  void updateField();
  void moveSnake();
  bool checkAppleCollision(Point head);
  bool checkWallCollision(Point head);
  void increaseSpeed();
  void spawnApple();
  void resetGame();
};

#endif
