#include "view.h"

#include <QApplication>
#include <QKeyEvent>
#include <QLinearGradient>
#include <QPainter>
#include <QRadialGradient>

View::View(Adapter* adapter, QWidget* parent)
    : QWidget(parent), adapter_(adapter) {
  setFixedSize(WINDOW_WIDTH, WINDOW_HEIGHT);
  setFocusPolicy(Qt::StrongFocus);
  gameTimer_ = new QTimer(this);
  connect(gameTimer_, &QTimer::timeout, this, [this]() {
    adapter_->updateGame();
    update();
  });

  gameTimer_->start(100);
}

void View::paintEvent(QPaintEvent* event) {
  if (!adapter_) {
    QPainter painter(this);
    painter.drawText(rect(), Qt::AlignCenter, "No adapter");
    return;
  }

  GameInfo_t gameState = adapter_->getGameState();
  QPainter painter(this);
  painter.setRenderHint(QPainter::Antialiasing);
  painter.setPen(Qt::white);
  painter.drawText(305, 140, QString("Pause: %1").arg(gameState.pause));

  int blockCount = 0;
  for (int y = 0; y < 20; ++y) {
    for (int x = 0; x < 10; ++x) {
      if (gameState.field[y][x] != 0) blockCount++;
    }
  }
  painter.drawText(305, 160, QString("Field blocks: %1").arg(blockCount));

  int nextCount = 0;
  if (gameState.next != nullptr) {
    for (int i = 0; i < 4; i++) {
      for (int j = 0; j < 4; j++) {
        if (gameState.next[i][j] != 0) {
          nextCount++;
        }
      }
    }
  }
  painter.drawText(305, 180, QString("Next blocks: %1").arg(nextCount));

  if (gameTimer_->interval() != gameState.speed) {
    gameTimer_->setInterval(gameState.speed);
  }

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
    if (gameState.next != nullptr) {
      painter.drawText(305, 100, "Next:");
      for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
          if (gameState.next[i][j]) {
            QRect nextRect(305 + j * 20, 120 + i * 20, 18, 18);

            if (gameState.next[i][j] == 1) {
              painter.setBrush(QColor(120, 255, 255));
            } else if (gameState.next[i][j] == 2) {
              painter.setBrush(QColor(120, 120, 255));
            } else if (gameState.next[i][j] == 3) {
              painter.setBrush(QColor(255, 200, 120));
            } else if (gameState.next[i][j] == 4) {
              painter.setBrush(QColor(255, 255, 120));
            } else if (gameState.next[i][j] == 5) {
              painter.setBrush(QColor(120, 255, 120));
            } else if (gameState.next[i][j] == 6) {
              painter.setBrush(QColor(255, 120, 255));
            } else if (gameState.next[i][j] == 7) {
              painter.setBrush(QColor(255, 120, 120));
            }

            painter.setPen(QPen(Qt::black, 1));
            painter.drawEllipse(nextRect);
          }
        }
      }
    }

    for (int y = 0; y < 20; ++y) {
      for (int x = 0; x < 10; ++x) {
        QRect circleRect(x * cellSize + margin, y * cellSize + margin,
                         circleSize, circleSize);

        if (gameState.field[y][x] == 1) {
          QRadialGradient gradient(circleRect.center(), circleSize / 2);
          gradient.setColorAt(0, QColor(120, 255, 255));
          gradient.setColorAt(0.7, QColor(60, 200, 200));
          gradient.setColorAt(1, QColor(40, 160, 160));
          painter.setBrush(gradient);
          painter.setPen(QPen(QColor(30, 120, 120), 2));
          painter.drawEllipse(circleRect);
        } else if (gameState.field[y][x] == 2) {
          QRadialGradient gradient(circleRect.center(), circleSize / 2);
          gradient.setColorAt(0, QColor(120, 120, 255));
          gradient.setColorAt(0.7, QColor(60, 60, 200));
          gradient.setColorAt(1, QColor(40, 40, 160));
          painter.setBrush(gradient);
          painter.setPen(QPen(QColor(30, 30, 120), 2));
          painter.drawEllipse(circleRect);
        } else if (gameState.field[y][x] == 3) {
          QRadialGradient gradient(circleRect.center(), circleSize / 2);
          gradient.setColorAt(0, QColor(255, 200, 120));
          gradient.setColorAt(0.7, QColor(255, 150, 60));
          gradient.setColorAt(1, QColor(200, 120, 40));
          painter.setBrush(gradient);
          painter.setPen(QPen(QColor(180, 100, 30), 2));
          painter.drawEllipse(circleRect);
        } else if (gameState.field[y][x] == 4) {
          QRadialGradient gradient(circleRect.center(), circleSize / 2);
          gradient.setColorAt(0, QColor(255, 255, 120));
          gradient.setColorAt(0.7, QColor(255, 255, 60));
          gradient.setColorAt(1, QColor(200, 200, 40));
          painter.setBrush(gradient);
          painter.setPen(QPen(QColor(180, 180, 30), 2));
          painter.drawEllipse(circleRect);
        } else if (gameState.field[y][x] == 5) {
          QRadialGradient gradient(circleRect.center(), circleSize / 2);
          gradient.setColorAt(0, QColor(120, 255, 120));
          gradient.setColorAt(0.7, QColor(60, 200, 60));
          gradient.setColorAt(1, QColor(40, 160, 40));
          painter.setBrush(gradient);
          painter.setPen(QPen(QColor(30, 120, 30), 2));
          painter.drawEllipse(circleRect);
        } else if (gameState.field[y][x] == 6) {
          QRadialGradient gradient(circleRect.center(), circleSize / 2);
          gradient.setColorAt(0, QColor(255, 120, 255));
          gradient.setColorAt(0.7, QColor(200, 60, 200));
          gradient.setColorAt(1, QColor(160, 40, 160));
          painter.setBrush(gradient);
          painter.setPen(QPen(QColor(120, 30, 120), 2));
          painter.drawEllipse(circleRect);
        } else if (gameState.field[y][x] == 7) {
          QRadialGradient gradient(circleRect.center(), circleSize / 2);
          gradient.setColorAt(0, QColor(255, 120, 120));
          gradient.setColorAt(0.7, QColor(255, 60, 60));
          gradient.setColorAt(1, QColor(200, 40, 40));
          painter.setBrush(gradient);
          painter.setPen(QPen(QColor(180, 30, 30), 2));
          painter.drawEllipse(circleRect);
        }
      }
    }
  } else if (gameState.pause == 1) {
    painter.drawText(130, 200, "PAUSED");
    painter.drawText(80, 220, "Press -p to continue");
    painter.drawText(130, 280, "'q'-QUIT");
  } else if (gameState.pause == 2) {
    painter.drawText(90, 200, "PRESS ENTER BUTTON");
    painter.drawText(110, 220, "TO START GAME!");
    painter.drawText(130, 280, "'q'-QUIT");
  } else if (gameState.pause == 3) {
    painter.drawText(140, 200, "EXIT ?");
    painter.drawText(100, 220, "ARE YOU SURE ?");
    painter.drawText(60, 240, "'Left' - continue, 'Right' - Exit");
  } else if (gameState.pause == 4) {
    painter.drawText(110, 220, "GAME OVER");
    painter.drawText(90, 240, "ENTER - Try again");
    painter.drawText(120, 260, "'q'-QUIT");
    if (gameState.high_score < gameState.score) {
      painter.drawText(81, 460, " CONGRATULATIONS!!!! ");
      painter.drawText(80, 480, "  NEW WORLD RECORD  ");
      painter.drawText(80, 500, "                    ");
      painter.drawText(145, 520, QString("%1").arg(gameState.score));
    }
  }
}

void View::keyPressEvent(QKeyEvent* event) {
  if (!adapter_) return;

  UserAction_t action = None;
  GameInfo_t gameState = adapter_->getGameState();
  switch (event->key()) {
    case Qt::Key_Left:
      action = Left;
      break;
    case Qt::Key_Right:
      action = Right;
      break;
    case Qt::Key_Up:
      action = Up;
      break;
    case Qt::Key_Down:
      action = Down;
      break;
    case Qt::Key_P:
      action = Pause;
      break;
    case Qt::Key_Return:
    case Qt::Key_Enter:
      action = Start;
      break;
    case Qt::Key_Q:
      action = Terminate;
      break;
    case Qt::Key_Space:
      action = Action;
      break;
  }

  if (action != None) {
    if (gameState.pause == 2) {
      if (action == Terminate) {
        QApplication::quit();
      }
    }
    if (gameState.pause == 3) {
      if (action == Right) {
        QApplication::quit();
        return;
      } else if (action == Left) {
        adapter_->userInput(Left, false);
      }
    } else {
      adapter_->userInput(action, false);
    }
  }
  update();
}