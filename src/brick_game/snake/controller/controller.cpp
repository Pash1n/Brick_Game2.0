#include "controller.h"

#include <stdio.h>

#include "../model/model.h"  // Закомментил пока

Controller::Controller() { model_ = new Model(); }

void Controller::startNewGame() {
  // if (model_) // Будем запускать новую игру
}

GameInfo_t& Controller::controllerGetGameState() {
  return model_->getGameState();  // Берем состояние игры у Model
}

void Controller::handleUserAction(UserAction_t action) {
  GameInfo_t& state = controllerGetGameState();
  switch (action) {
    case Start:
      if (state.pause == 1 || state.pause == 4) {
        state.pause = 0;
      } else if (state.pause == 3) {
        model_->resetGame();
        state.pause = 0;
      }
      break;
    case Pause:
      if (state.pause == 2) {
        state.pause = 0;
        break;
      } else if (state.pause == 0) {
        state.pause = 2;
      }
      break;
    case Terminate:
      if (state.pause != 4) {
        state.pause = 4;
      }
      break;
  }
  if (model_) {
    model_->userInput(action, false);
  }
}

void Controller::updateGame() {
  GameInfo_t& gameState = model_->getGameState();
  printf("%d", gameState.pause);
  if (!gameState.pause && gameState.field) {
    model_->moveSnake();
    model_->updateField();
  }
}