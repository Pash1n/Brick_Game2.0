#ifndef CONTROLLER_H
#define CONTROLLER_H

#include "../common/types.h"
#include "../model/model.h"

class Model;  // Предварительное объявление (говорим компилятору что класс Model
              // существует)

class Controller {
 private:
  Model* model_;

 public:
  Controller();               // Конструктор
  void updateGame();          // Обновить игру (будет вызываться по таймеру)
  void startNewGame();        // Начать новую игру
  GameInfo_t getGameState();  // Получить текущее состояние игры для отрисовки
  void handleUserAction(
      UserAction_t action);  // Обработать действие пользователя (клавиши)
};

#endif