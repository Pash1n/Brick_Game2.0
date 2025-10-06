#include "view.h"

#include <QPainter>

#include "../controller/controller.h"

View::View(Controller* controller, QWidget* parent)
    : QWidget(parent), controller_(controller) {
  GameInfo_t gameState = controller_->controllerGetGameState();
  printf("%d\n", gameState.speed);
  setFixedSize(500, 600);
  setFocusPolicy(Qt::StrongFocus);  // ВАЖНО: разрешаем фокус для клавиш
  gameTimer_ = new QTimer(this);
  connect(gameTimer_, &QTimer::timeout, this, [this]() {
    controller_->updateGame();  // ОБНОВЛЯЕМ ИГРУ
    update();                   // ПЕРЕРИСОВЫВАЕМ ЭКРАН
  });
  gameTimer_->start(gameState.speed);  // Таймер срабатывает каждые 200 мс
}

void View::paintEvent(QPaintEvent* event) {
    GameInfo_t gameState = controller_->controllerGetGameState();
  if (gameTimer_->interval() != gameState.speed) {
    gameTimer_->setInterval(gameState.speed);
  }
  QPainter painter(this);
  painter.setRenderHint(QPainter::Antialiasing);

  // Градиентный фон
  painter.drawLine(150, 0, 150, 100);
  QLinearGradient bgGradient(0, 0, 0, height());
  bgGradient.setColorAt(0, QColor(30, 30, 60));
  bgGradient.setColorAt(1, QColor(10, 10, 30));
  painter.fillRect(rect(), bgGradient);
  painter.setPen(QPen(Qt::white, 3));
  painter.drawRect(0, 0, 300, 600);
  painter.drawRect(300, 0, 200, 600);
  painter.drawText(305, 20, QString("Score: %1").arg(gameState.score));
  painter.drawText(305, 40, QString("Level: %1").arg(gameState.level));

  int cellSize = 30;
  int margin = 4;
  int circleSize = cellSize - 2 * margin;

  if (gameState.field) {
    for (int y = 0; y < 20; ++y) {
      for (int x = 0; x < 10; ++x) {
        QRect circleRect(x * cellSize + margin, y * cellSize + margin,
                         circleSize, circleSize);

        if (gameState.field[y][x] == 1) {
          QRadialGradient gradient(circleRect.center(), circleSize / 2);
          gradient.setColorAt(0,
                              QColor(120, 255, 120));  // Светло-зеленый центр
          gradient.setColorAt(0.7, QColor(60, 200, 60));  // Средний зеленый
          gradient.setColorAt(1, QColor(40, 160, 40));    // Темно-зеленый край

          painter.setBrush(gradient);
          painter.setPen(QPen(QColor(30, 120, 30), 2));  // Темная обводка
          painter.drawEllipse(circleRect);
        } else if (gameState.field[y][x] == 2) {
          // Градиент для еды
          QRadialGradient gradient(circleRect.center(), circleSize / 2);
          gradient.setColorAt(0,
                              QColor(255, 150, 150));  // Светло-красный центр
          gradient.setColorAt(0.7, QColor(255, 80, 80));  // Средний красный
          gradient.setColorAt(1, QColor(200, 50, 50));    // Темно-красный край

          painter.setBrush(gradient);
          painter.setPen(QPen(QColor(180, 40, 40), 2));  // Темная обводка
          painter.drawEllipse(circleRect);
        }
      }
    }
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