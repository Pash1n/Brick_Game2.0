#ifndef CONTROLLER_H
#define CONTROLLER_H

#include "../../common/types.h"
#include "../model/model.h"

namespace s21 {

class Model; 
             

class Controller {
 private:
  Model* model_;
  bool quit = false;

 public:
  Controller();
  void updateGame();
  bool getQuit();
  GameInfo_t& getGameState();  
  void userInput(UserAction_t action,
                 bool hold); 
};
}  // namespace s21

#endif