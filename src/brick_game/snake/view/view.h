#ifndef VIEW_H
#define VIEW_H

#include "../common/types.h"
#include "../controller/controller.h"

class View {
 private:
  Controller* Controller;

 public:
  void draw(GameInfo_t state);
  void userInput(UserAction_t action, bool hold);
};

#endif