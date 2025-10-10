#ifndef VIEW_H
#define VIEW_H

#include <QApplication>
#include <QKeyEvent>
#include <QLinearGradient>
#include <QPaintEvent>
#include <QPainter>
#include <QPen>
#include <QRadialGradient>
#include <QTimer>
#include <QWidget>

#include "../../brick_game/snake/common/types.h"
#include "../../brick_game/snake/controller/controller.h"

#define CELL_SIZE 30
#define MARGIN 4
#define CIRCLE_SIZE CELL_SIZE - 2 * MARGIN

namespace s21 {

class View : public QWidget {
 public:
  View(Controller* controller, QWidget* parent = nullptr);
  void paintEvent(QPaintEvent* event);
  void keyPressEvent(QKeyEvent* event);

 private:
  void drawGame(UserAction_t state);
  void drawField();
  Controller* controller_;
  QTimer* gameTimer_;
};
}  // namespace s21

#endif