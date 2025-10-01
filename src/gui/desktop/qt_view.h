#include <QTimer>   //это нужно исправить
#include <QWidget>  //это нужно исправить

#include "../../brick_game/snake/controller/controller.h"
#include "../../brick_game/snake/view/view.h"

class QtView : public QWidget {
  Q_OBJECT

 private:
  QTimer* gameTimer;
  Controller* controller;

 public:
  QtView(Controller* ctrl);
  void draw(GameInfo_t state);

 protected:
  void paintEvent(QPaintEvent* event);
  void keyPressEvent(QKeyEvent* event);
};