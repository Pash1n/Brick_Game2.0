#ifndef MODEL_H
#define MODEL_H

#include "../common/types.h"

namespace s21 {

class Model {


 private:
  void init_game();
  GameInfo_t gameState_;
  Point snake[FIELD_WIDTH * FIELD_HEIGHT];
  int snakeLen;
  int oldSpeed;
  bool boosted;
  bool goQuit;
  UserAction_t direction;
  UserAction_t nextDirection;
  Point apple;

 public:
  Model();
  ~Model();
  GameInfo_t& getGameState();
  void updateField();
  void moveSnake();
  bool checkAppleCollision(Point head);
  bool checkWallCollision(Point head);
  bool checkSnakeCollision(Point head);
  void increaseSpeed();
  void spawnApple();
  void resetGame();
  void handleStartAction();
  void handlePauseAction();
  bool handleTerminateAction();
  void handleDirectionInput(UserAction_t action);
  int getSnakeLen();
  void boostSpeed();
  void gameOver();
};
}  // namespace s21
#endif
