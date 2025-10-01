#include <iostream>

#include "brick_game/snake/model/model.h"

int main(int argc, char *argv[]) {
  QApplication app(argc, argv);

  Controller controller;
  QtView view(&controller);

  view.show();
  return app.exec();
}