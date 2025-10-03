#ifndef VIEW_H
#define VIEW_H

#include <QKeyEvent>
#include <QTimer>
#include <QWidget>

#include "../common/types.h"
#include "../controller/controller.h"

class View : public QWidget {
 public:
  View(Controller* controller, QWidget* parent = nullptr);
  void paintEvent(QPaintEvent* event);
  void keyPressEvent(QKeyEvent* event);

 private:
  Controller* controller_;
  QTimer* gameTimer_;
};

#endif