#include "controller.h"

#include "../model/model.h"

using namespace s21;

Controller::Controller() {
  model_ = new Model();
  quit = false;
}

GameInfo_t& Controller::getGameState() {
  return model_->getGameState();  // Берем состояние игры у Model
}

void Controller::handleUserAction(UserAction_t action) {
  switch (action) {
    case Start:
      model_->handleStartAction();
      break;
    case Pause:
      model_->handlePauseAction();
      break;
    case Terminate:
      quit = model_->handleTerminateAction();
      break;
    case Action:
      model_->boostSpeed();
      updateGame();
      break;
    case Left:
    case Right:
    case Up:
    case Down:
      model_->handleDirectionInput(action);
      break;
  }
}

void Controller::updateGame() {
  GameInfo_t& gameState = model_->getGameState();
  if (!gameState.pause && gameState.field) {
    model_->moveSnake();
    model_->updateField();
  }
}

bool Controller::getQuit() { return quit; }