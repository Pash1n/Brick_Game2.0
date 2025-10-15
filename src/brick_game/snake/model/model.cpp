#include "model.h"

#include <time.h>

#include <fstream>
#include <iostream>
#include <random>

using namespace s21;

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

void Model::init_game() { // происходит инит и сбрасывается pause
  srand(time(nullptr));
  gameState_ = {};
  snakeLen = 4;
  direction = Up;
  nextDirection = Up;
  oldSpeed = gameState_.speed;
  boosted = false;
  std::fstream in("highscore.hsc");
  if (in.is_open()) {
    in >> gameState_.high_score;
  }
  in.close();
  gameState_.pause = 2;
  gameState_.level = 1;
  gameState_.speed = 550;
  gameState_.score = 0;
  gameState_.field = new int*[FIELD_HEIGHT];
  for (int i = 0; i < FIELD_HEIGHT; ++i) {
    gameState_.field[i] = new int[FIELD_WIDTH]();
  }
  for (int i = 0; i < MAX_LEN_SNAKE; ++i) {
    snake[i] = make_point(0, 0);
  }
  apple = make_point(0, 0);
  gameState_.field[apple.x][apple.y] = 2;
  snake[0] = make_point(16, 5);
  snake[1] = make_point(17, 5);
  snake[2] = make_point(18, 5);
  snake[3] = make_point(19, 5);

  spawnApple();
  updateField();
}

GameInfo_t& Model::updateCurrentState() { return gameState_; }

void Model::updateField() {
  for (int i = 0; i < FIELD_HEIGHT; ++i) {
    for (int j = 0; j < FIELD_WIDTH; ++j) {
      gameState_.field[i][j] = 0;
    }
  }
  gameState_.field[snake[0].x][snake[0].y] = 3;
  for (int i = 1; i < snakeLen; ++i) {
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

  if (!checkWallCollision(headSnake) && !checkSnakeCollision(headSnake)) {
    checkAppleCollision(headSnake);
    for (int i = snakeLen - 1; i > 0; --i) {
      snake[i] = snake[i - 1];
    }
    snake[0] = headSnake;
  } else {
    gameOver();
  }
}

bool Model::checkAppleCollision(Point head) {
  bool res = false;
  if (head.x == apple.x && head.y == apple.y) {
    snake[snakeLen] = snake[snakeLen - 1];
    snakeLen++;
    gameState_.score++;
    if (gameState_.score % 5 == 0) {
      if (gameState_.level < 10) {
        gameState_.level++;
        increaseSpeed();
      }
    }
    res = true;
    spawnApple();
  }
  return res;
}

bool Model::checkWallCollision(Point head) {
  bool res = head.x >= FIELD_HEIGHT || head.y >= FIELD_WIDTH || head.x < 0 ||
             head.y < 0;
  return res;
}

bool Model::checkSnakeCollision(Point head) {
  bool res = false;
  for (int i = 3; i < snakeLen && !res; ++i) {
    res = head.x == snake[i].x && head.y == snake[i].y;
  }
  return res;
}

void Model::gameOver() {
  gameState_.pause = 4;
  if (gameState_.high_score < gameState_.score) {
    gameState_.high_score = gameState_.score;
    std::ofstream out("highscore.hsc");
    if (out.is_open()) {
      out << gameState_.high_score << std::endl;
    }
    out.close();
  }
  resetGame();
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
  if (boosted == true) {
    if (oldSpeed > 100) {
      oldSpeed -= 50;
    }
  } else {
    if (gameState_.speed > 100) {
      gameState_.speed -= 50;
    }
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

void Model::boostSpeed() {
  if (!gameState_.pause) {
    if (gameState_.speed > 200) {
      oldSpeed = gameState_.speed;
      gameState_.speed = 200;
      boosted = true;
    } else {
      gameState_.speed = oldSpeed;
      boosted = false;
    }
  }
}

void Model::StartAction() {
  if (gameState_.pause == 2) {
    resetGame();
    gameState_.pause = 0;
  }
  if (gameState_.pause == 3) {
    gameState_.pause = 0;
  }
}
void Model::PauseAction() {
  if (gameState_.pause == 1) {
    gameState_.pause = 0;
  } else if (gameState_.pause == 0) {
    gameState_.pause = 1;
  }
}
void Model::TerminateAction() {
  if (gameState_.pause != 3) {
    gameState_.pause = 3;
  }
}
void Model::DirectionInput(UserAction_t action) {
  if (gameState_.pause == 3) {
    if(action == Right) {
      gameState_.pause = 4;
    } else if (action == Left) {
      gameState_.pause = 0;
    }
  } else if (action == Up && direction != Down || action == Down && direction != Up ||
      action == Left && direction != Right ||
      action == Right && direction != Left) {
    nextDirection = action;
  }
}

Point Model::make_point(int x, int y) {
  Point p;
  p.x = x;
  p.y = y;
  return p;
}