#include "model.h"

#include <time.h>

#include <random>

Model::Model() { init_game(); }

Model::~Model() {
  if (gameState_.field) {
    for (int i = 0; i < FIELD_HEIGHT; ++i) {
      delete[] gameState_.field[i];
    }
    delete[] gameState_.field;
    gameState_.field = nullptr;
  }
}

void Model::init_game() {
  srand(time(nullptr));
  gameState_ = {};
  snakeLen = 4;
  direction = Up;
  nextDirection = Up;
  gameState_.pause = 1;
  gameState_.level = 1;
  gameState_.speed = 500;
  gameState_.score = 0;
  gameState_.field = new int*[FIELD_HEIGHT];
  for (int i = 0; i < FIELD_HEIGHT; ++i) {
    gameState_.field[i] = new int[FIELD_WIDTH]();
  }
  spawnApple();
  gameState_.field[apple.x][apple.y] = 2;
  snake[0] = Point(16, 5);
  snake[1] = Point(17, 5);
  snake[2] = Point(18, 5);
  snake[3] = Point(19, 5);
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
  if (nextDirection != Action) {
    direction = nextDirection;
    nextDirection = Action;
  }
  Point headSnake = snake[0];
  if (direction == Up) headSnake.x--;
  if (direction == Down) headSnake.x++;
  if (direction == Left) headSnake.y--;
  if (direction == Right) headSnake.y++;
  if (!checkWallCollision(headSnake)) {
    for (int i = snakeLen - 1; i > 0; --i) {
      snake[i] = snake[i - 1];
    }
    snake[0] = headSnake;
    checkAppleCollision(headSnake);
    updateField();
  }
}

void Model::userInput(UserAction_t action, bool hold) {
  if (action == Up && direction != Down || action == Down && direction != Up ||
      action == Left && direction != Right ||
      action == Right && direction != Left) {
    nextDirection = action;
  }
}
bool Model::checkAppleCollision(Point head) {
  bool res = false;
  if (head.x == apple.x && head.y == apple.y) {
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

bool Model::checkWallCollision(Point head) {
  bool res = false;
  if (head.x >= FIELD_HEIGHT || head.y >= FIELD_WIDTH || head.x < 0 ||
      head.y < 0) {
    gameState_.pause = 3;
    res = true;
  }
  return res;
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
  if (gameState_.speed > 50) {
    gameState_.speed -= 50;
  }
}

void Model::resetGame() {
  if (gameState_.field) {
    for (int i = 0; i < FIELD_HEIGHT; ++i) {
      delete[] gameState_.field[i];
    }
    delete[] gameState_.field;
    gameState_.field = nullptr;
  }
  init_game();
}