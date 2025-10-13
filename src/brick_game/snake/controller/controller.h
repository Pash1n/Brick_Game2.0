#ifndef CONTROLLER_H
#define CONTROLLER_H

#include "../../common/types.h"
#include "../model/model.h"

namespace s21 {

class Model;  // Предварительное объявление (говорим компилятору что класс Model
              // существует)

class Controller {
 private:
  Model* model_;
  bool quit = false;

 public:
  Controller();  // Конструктор
  void updateGame();
  bool getQuit();
  GameInfo_t& getGameState();  // Получить текущее состояние игры для отрисовки
  void userInput(UserAction_t action,
                 bool hold);  // Обработать действие пользователя (клавиши)
};
}  // namespace s21

#endif