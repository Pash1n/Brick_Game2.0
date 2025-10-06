#include "controller.h"

#include "../model/model.h"  // Закомментил пока

Controller::Controller() { model_ = new Model(); }

void Controller::startNewGame() {
  // if (model_) // Будем запускать новую игру
}

GameInfo_t Controller::controllerGetGameState() {
  GameInfo_t state = {0};
  if (model_) {
    return model_->getGameState();  // Берем состояние игры у Model
  }
  return state;
}

void Controller::handleUserAction(UserAction_t action) {
  if (model_) {
    // Передаем действие в Model (hold=false - одиночное нажатие)
    model_->userInput(action, false);
  }
}

void Controller::updateGame() {
  model_->moveSnake();
  model_->updateField();  // Обновляем поле после движения
}