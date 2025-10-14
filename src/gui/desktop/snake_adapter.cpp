#include "tetris_adapter.h"

static int tickCounter = 0;

TetrisAdapter::TetrisAdapter() { init_game(); }

void TetrisAdapter::userInput(UserAction_t action, bool hold) {
  ::userInput(action, hold);
}

GameInfo_t TetrisAdapter::getGameState() { return ::updateCurrentState(); }

void TetrisAdapter::updateGame() {
  tickCounter++;

  // Падаем каждые 5 тиков (регулируй скорость здесь)
  // Меньше число = быстрее падение
  if (tickCounter >= 5) {
    // Принудительно двигаем фигуру вниз
    ::userInput(Down, false);
    tickCounter = 0;
  }
}