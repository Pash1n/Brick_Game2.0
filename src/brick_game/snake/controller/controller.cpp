#include "controller.h"

#include "../model/model.h"

using namespace s21;

Controller::Controller() {
  model_ = new Model();
  quit = false;
}

GameInfo_t& Controller::getGameState() {
  return model_->updateCurrentState();  // Берем состояние игры у Model
}

void Controller::userInput(UserAction_t action, bool hold) {
  switch (action) {
    case Start:
      model_->StartAction();
      break;
    case Pause:
      model_->PauseAction();
      break;
    case Terminate:
      quit = model_->TerminateAction();
      break;
    case Action:
      model_->boostSpeed();
      break;
    case Left:
    case Right:
    case Up:
    case Down:
      model_->DirectionInput(action);
      break;
  }
}

void Controller::updateGame() {
  GameInfo_t& gameState = model_->updateCurrentState();
  if (!gameState.pause && gameState.field) {
    model_->moveSnake();
    model_->updateField();
  }
}

bool Controller::getQuit() { return quit; }