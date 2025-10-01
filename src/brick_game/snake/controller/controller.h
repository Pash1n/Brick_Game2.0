#ifndef CONTROLLER_H
#define CONTROLLER_H

#include "../common/types.h"
#include "../model/model.h"

class Controller {
 private:
  Model* Model;

 public:
  void updateGame();    // Обновить игру (по таймеру)
  void startNewGame();  // Начать новую игру
  GameInfo_t getGameState();
  void handleUserAction(UserAction_t action);
};

#endif