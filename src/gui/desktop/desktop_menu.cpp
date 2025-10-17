#include <QApplication>
#include <QDialog>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

#include "../../brick_game/common/types.h"
#include "snake_adapter.h"
#include "tetris_adapter.h"
#include "view.h"

int main(int argc, char *argv[]) {
  QApplication app(argc, argv);
  int gameType = GAME_NONE;

  // Простое диалоговое окно выбора игры
  QDialog menu;
  menu.setWindowTitle("BrickGame 2.0");
  menu.move(100, 100);
  menu.setFixedSize(250, 150);

  QVBoxLayout *layout = new QVBoxLayout(&menu);

  QLabel *label = new QLabel("Choose game:");
  QPushButton *tetrisBtn = new QPushButton("Tetris");
  QPushButton *snakeBtn = new QPushButton("Snake");

  layout->addWidget(label);
  layout->addWidget(tetrisBtn);
  layout->addWidget(snakeBtn);

  Adapter *adapter = nullptr;

  QObject::connect(tetrisBtn, &QPushButton::clicked, [&]() {
    adapter = new TetrisAdapter();
    gameType = GAME_TETRIS;
    menu.accept();
  });

  QObject::connect(snakeBtn, &QPushButton::clicked, [&]() {
    adapter = new SnakeAdapter();
    gameType = GAME_SNAKE;
    menu.accept();
  });

  // Показываем меню и ждем выбора
  menu.exec();

  if (adapter) {
    View view(adapter);
    view.setWindowTitle(gameType == GAME_TETRIS ? "Tetris" : "Snake");
    view.move(100, 100);
    view.show();
    return app.exec();
  }

  return 0;
}