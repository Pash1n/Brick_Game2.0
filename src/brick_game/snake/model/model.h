#ifndef MODEL_H
#define MODEL_H

#include "../common/types.h"

class Model {
 public:
  void userInput(UserAction_t action, bool hold);
  GameInfo_t updateCurrentState();
};

#endif
