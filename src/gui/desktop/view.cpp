#include "view.h"

#include "../../brick_game/snake/controller/controller.h"

using namespace s21;

View::View(Controller* controller, QWidget* parent)
    : QWidget(parent), controller_(controller) {
  GameInfo_t gameState = controller_->getGameState();
  setFixedSize(WINDOW_WIDTH, WINDOW_HEIGHT);
  setFocusPolicy(Qt::StrongFocus);  // ВАЖНО: разрешаем фокус для клавиш
  gameTimer_ = new QTimer(this);
  connect(gameTimer_, &QTimer::timeout, this, [this]() {
    controller_->updateGame();  // ОБНОВЛЯЕМ ИГРУ
    update();                   // ПЕРЕРИСОВЫВАЕМ ЭКРАН
  });
  gameTimer_->start(gameState.speed);  // Таймер срабатывает каждые мс
}

void View::paintEvent(QPaintEvent* event) {
  GameInfo_t gameState = controller_->getGameState();
  QPainter painter(this);
  painter.setRenderHint(QPainter::Antialiasing);
  if (gameTimer_->interval() != gameState.speed) {
    gameTimer_->setInterval(gameState.speed);
  }

  // Градиентный фон
  QLinearGradient bgGradient(0, 0, 0, height());
  bgGradient.setColorAt(0, QColor(30, 30, 60));
  bgGradient.setColorAt(1, QColor(10, 10, 30));
  painter.fillRect(rect(), bgGradient);
  painter.setPen(QPen(Qt::white, 3));
  painter.drawRect(0, 0, 300, 600);
  painter.drawRect(300, 0, 200, 600);
  painter.drawText(305, 20, QString("Score: %1").arg(gameState.score));
  painter.drawText(305, 40, QString("Level: %1").arg(gameState.level));
  painter.drawText(305, 60, QString("Speed: %1").arg(gameState.speed));
  painter.drawText(305, 580,
                   QString("Highscore: %1").arg(gameState.high_score));

  int cellSize = 30;
  int margin = 4;
  int circleSize = cellSize - 2 * margin;

  if (gameState.pause == 0) {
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
        } else if (gameState.field[y][x] == 3) {
          QRadialGradient gradient(circleRect.center(), circleSize / 2);
          gradient.setColorAt(0, QColor(30, 90, 30));    // Светло-зеленый центр
          gradient.setColorAt(0.7, QColor(20, 70, 20));  // Средний зеленый
          gradient.setColorAt(1, QColor(10, 50, 10));    // Темно-зеленый край

          painter.setBrush(gradient);
          painter.setPen(QPen(QColor(rand() % 255, rand() % 255, rand() % 255),
                              3));  // Темная обводка
          painter.drawEllipse(circleRect);
        }
      }
    }
  } else if (gameState.pause == 1) {
    painter.drawText(110, 200, "WELCOME");
    painter.drawText(50, 220, "Press ENTER to START GAME");
  } else if (gameState.pause == 2) {
    painter.drawText(130, 200, "PAUSE");
    painter.drawText(40, 220, "Press 'P' button to CONTINUE");
  } else if (gameState.pause == 3) {
    painter.drawText(120, 200, "YOU LOSE");
    painter.drawText(60, 220, "Press ENTER to START AGAIN");
    painter.drawText(80, 240, "Press 'Q' button to EXIT");
    painter.drawText(120, 300, "Your Score:");
    painter.drawText(147, 320, QString("%1").arg(gameState.score));
    painter.drawText(120, 380, "High Score:");
    painter.drawText(147, 400, QString("%1").arg(gameState.high_score));
  } else if (gameState.pause == 4) {
    painter.drawText(140, 200, "EXIT ?");
    painter.drawText(100, 220, "ARE YOU SURE ?");
    painter.drawText(60, 240, "'Q' - Exit, 'ENTER' - continue");
  } else if (gameState.pause == 5) {
    painter.drawText(110, 240, "ARE YOU CRAZY!?");
    painter.drawText(120, 260, "YOU WIN!!!");
  }
}

void View::keyPressEvent(QKeyEvent* event) {
  GameInfo_t& state = controller_->getGameState();
  switch (event->key()) {
    case Qt::Key_Left:
      controller_->userInput(Left, false);
      break;
    case Qt::Key_Right:
      controller_->userInput(Right, false);
      break;
    case Qt::Key_Up:
      controller_->userInput(Up, false);
      break;
    case Qt::Key_Down:
      controller_->userInput(Down, false);
      break;
    case Qt::Key_P:
      controller_->userInput(Pause, false);
      break;
    case Qt::Key_Return:
    case Qt::Key_Enter:
      controller_->userInput(Start, false);
      break;
    case Qt::Key_Q:
      controller_->userInput(Terminate, false);
      if (controller_->getQuit()) {
        QApplication::quit();
      }
      break;
    case Qt::Key_Space:
      controller_->userInput(Action, false);
      break;
  }

  update();
}