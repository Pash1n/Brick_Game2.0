#ifndef VIEW_H
#define VIEW_H

#include <QTimer>
#include <QWidget>

#include "game_adapter.h"

class View : public QWidget {
  Q_OBJECT
 public:
  View(Adapter* adapter, QWidget* parent = nullptr);
  void paintEvent(QPaintEvent* event) override;
  void keyPressEvent(QKeyEvent* event) override;
  void setGradient(QPainter& painter, const QRect& rect, int type);

 private:
  Adapter* adapter_;
  QTimer* gameTimer_;
  // int gameType;
};

#endif