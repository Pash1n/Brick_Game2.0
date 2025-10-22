#ifndef MODEL_H
#define MODEL_H

#include "../../common/types.h"

namespace s21 {

class Model {
 private:
  void init_game();
  GameInfo_t gameState_;
  Point snake[FIELD_WIDTH * FIELD_HEIGHT];
  int start_score;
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
  GameInfo_t& updateCurrentState();
  Point make_point(int x, int y);
  void updateField();
  void moveSnake();
  bool checkAppleCollision(Point head);
  bool checkWallCollision(Point head);
  bool checkSnakeCollision(Point head);
  void increaseSpeed();
  void spawnApple();
  void resetGame();
  void StartAction();
  void PauseAction();
  void TerminateAction();
  void DirectionInput(UserAction_t action);
  void boostSpeed();
  void gameOver();
};
}  // namespace s21
#endif
