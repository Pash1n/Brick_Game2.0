#ifndef ADAPTER_H
#define ADAPTER_H

#include "../../brick_game/common/types.h"

class Adapter {
 public:
  virtual ~Adapter() = default;
  virtual void userInput(UserAction_t action, bool hold) = 0;
  virtual GameInfo_t getGameState() = 0;
  virtual void updateGame() = 0;
};

#endif