#ifndef VIEW_H
#define VIEW_H

#include <QApplication>
#include <QKeyEvent>
#include <QLinearGradient>  // Добавьте это
#include <QPaintEvent>      // Добавьте это
#include <QPainter>
#include <QPen>             // Добавьте это
#include <QRadialGradient>  // Добавьте это
#include <QTimer>
#include <QWidget>

#include "../common/types.h"
#include "../controller/controller.h"

namespace s21 {

class View : public QWidget {
 public:
  View(Controller* controller, QWidget* parent = nullptr);
  void paintEvent(QPaintEvent* event);
  void keyPressEvent(QKeyEvent* event);

 private:
  Controller* controller_;
  QTimer* gameTimer_;
};
}  // namespace s21

#endif