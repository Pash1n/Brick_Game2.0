#include "view.h"

#include <QPainter>

#include "../controller/controller.h"

View::View(Controller* controller, QWidget* parent)
    : QWidget(parent), controller_(controller) {
  setFixedSize(300, 600);
  setFocusPolicy(Qt::StrongFocus);  // ВАЖНО: разрешаем фокус для клавиш
  gameTimer_ = new QTimer(this);
  connect(gameTimer_, &QTimer::timeout, this, [this]() {
    controller_->updateGame();  // ОБНОВЛЯЕМ ИГРУ
    update();                   // ПЕРЕРИСОВЫВАЕМ ЭКРАН
  });
  gameTimer_->start(200);  // Таймер срабатывает каждые 200 мс
}

void View::paintEvent(QPaintEvent* event) {
  QPainter painter(this);
  painter.fillRect(rect(), Qt::black);

  int cellSize = 30;
  painter.setPen(Qt::gray);
  for (int y = 0; y < 20; ++y) {
    for (int x = 0; x < 10; ++x) {
      QRect cellRect(x * cellSize, y * cellSize, cellSize, cellSize);
      painter.drawRect(cellRect);
    }
  }

  GameInfo_t gameState = controller_->getGameState();
  if (gameState.field) {
    for (int y = 0; y < 20; ++y) {
      for (int x = 0; x < 10; ++x) {
        QRect cellRect(x * cellSize, y * cellSize, cellSize, cellSize);
        if (gameState.field[y][x] == 1) {
          painter.fillRect(cellRect, Qt::green);
        } else if (gameState.field[y][x] == 2) {
          painter.fillRect(cellRect, Qt::red);
        }
      }
    }

    // ВАЖНО: ОЧИСТКА ПАМЯТИ!
    for (int i = 0; i < 20; ++i) {
      delete[] gameState.field[i];
    }
    delete[] gameState.field;
  }
}

void View::keyPressEvent(QKeyEvent* event) {
  switch (event->key()) {
    case Qt::Key_Left:
      controller_->handleUserAction(Left);
      break;
    case Qt::Key_Right:
      controller_->handleUserAction(Right);
      break;
    case Qt::Key_Up:
      controller_->handleUserAction(Up);
      break;
    case Qt::Key_Down:
      controller_->handleUserAction(Down);
      break;
  }
  update();
}