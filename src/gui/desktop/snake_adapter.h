#ifndef SNAKE_ADAPTER_H
#define SNAKE_ADAPTER_H

#include "../../brick_game/snake/controller/controller.h"
#include "game_adapter.h"

class SnakeAdapter : public Adapter {
 public:
  SnakeAdapter();
  ~SnakeAdapter() override = default;

  void userInput(UserAction_t action, bool hold) override;
  GameInfo_t getGameState() override;
  void updateGame() override;

 private:
  s21::Controller* controller_;
};

#endif