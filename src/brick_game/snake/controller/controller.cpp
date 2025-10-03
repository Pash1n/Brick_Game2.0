#include "controller.h"

#include "../model/model.h"  // Закомментил пока

Controller::Controller() { model_ = new Model(); }

void Controller::updateGame() {
  if (model_) model_->moveSnake();  // Будем обновлять состояние
  // игры
}

void Controller::startNewGame() {
  // if (model_) // Будем запускать новую игру
}

GameInfo_t Controller::getGameState() {
  GameInfo_t state = {0};  // Создаем пустое состояние игры
  if (model_) {
    return model_->updateCurrentState();  // Берем состояние игры у Model
  }
  return state;  // Возвращаем состояние для отрисовки
}

void Controller::handleUserAction(UserAction_t action) {
  if (model_) {
    // Передаем действие в Model (hold=false - одиночное нажатие)
    model_->userInput(action, false);
  }
}