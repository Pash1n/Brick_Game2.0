#include "model.h"

#include <time.h>

#include <random>

Model::Model() : direction(Up), snakeLen(4), gameState_{} {
  srand(time(nullptr));
  gameState_.field = new int*[FIELD_HEIGHT];
  for (int i = 0; i < FIELD_HEIGHT; ++i) {
    gameState_.field[i] = new int[FIELD_WIDTH]();
  }
  gameState_.level = 1;
  gameState_.speed = 500;
  gameState_.score = 0;
  gameState_.pause = 0;

  gameState_.field[apple.x][apple.y] = 2;
  snake[0] = Point(16, 5);
  snake[1] = Point(17, 5);
  snake[2] = Point(18, 5);
  snake[3] = Point(19, 5);
  spawnApple();
}

Model::~Model() {
  for (int i = 0; i < FIELD_HEIGHT; ++i) {
    delete[] gameState_.field[i];
  }
  delete[] gameState_.field;
}

GameInfo_t& Model::getGameState() { return gameState_; }

void Model::updateField() {
  for (int i = 0; i < FIELD_HEIGHT; ++i) {
    for (int j = 0; j < FIELD_WIDTH; ++j) {
      gameState_.field[i][j] = 0;
    }
  }
  for (int i = 0; i < snakeLen; ++i) {
    gameState_.field[snake[i].x][snake[i].y] = 1;
  }

  gameState_.field[apple.x][apple.y] = 2;
}

void Model::moveSnake() {
  Point headSnake = snake[0];
  if (direction == Up) headSnake.x--;
  if (direction == Down) headSnake.x++;
  if (direction == Left) headSnake.y--;
  if (direction == Right) headSnake.y++;
  for (int i = snakeLen - 1; i > 0; --i) {
    snake[i] = snake[i - 1];
  }
  snake[0] = headSnake;
  checkAppleCollision();
  checkWallCollision();
  updateField();
}

void Model::userInput(UserAction_t action, bool hold) {
  if (action == Up || action == Down || action == Left || action == Right) {
    direction = action;
  }
}
bool Model::checkAppleCollision() {
  bool res = false;
  if (snake[0].x == apple.x && snake[0].y == apple.y) {
    snake[snakeLen] = snake[snakeLen - 1];
    snakeLen++;
    gameState_.score++;
    if (gameState_.score % 5 == 0) {
      gameState_.level++;
      increaseSpeed();
    }
    res = true;
    spawnApple();
  }
  return res;
}

void Model::checkWallCollision() {
  if (snake[0].x >= FIELD_HEIGHT || snake[0].y >= FIELD_WIDTH) {
    exit(0);
  }
}
void Model::spawnApple() {
  bool onSnake = true;
  while (onSnake) {
    onSnake = false;
    apple.x = rand() % FIELD_HEIGHT;
    apple.y = rand() % FIELD_WIDTH;
    for (int i = 0; i < snakeLen && !onSnake; ++i) {
      if (apple.x == snake[i].x && apple.y == snake[i].y) {
        onSnake = true;
      }
    }
  }
}

void Model::increaseSpeed() {
  // Увеличиваем скорость (уменьшаем интервал)
  gameState_.speed -= 100;  // Например, на 50ms быстрее

  // Минимальная скорость (чтобы не стало слишком быстро)
  if (gameState_.speed < 100) {
    gameState_.speed = 100;
  }
}