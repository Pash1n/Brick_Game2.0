#include <QApplication>
#include <QMainWindow>

#include "brick_game/snake/controller/controller.h"
#include "brick_game/snake/view/view.h"

using namespace s21;

int main(int argc, char* argv[]) {
  QApplication app(argc, argv);
  Controller* controller = new Controller();
  View* view = new View(controller);
  QMainWindow window;
  window.setWindowTitle("Snake Game");
  window.setCentralWidget(view);
  window.show();

  return app.exec();
}
// g++ -I/usr/include/x86_64-linux-gnu/qt6
// -I/usr/include/x86_64-linux-gnu/qt6/QtWidgets
// -I/usr/include/x86_64-linux-gnu/qt6/QtCore
// -I/usr/include/x86_64-linux-gnu/qt6/QtGui -fPIC main.cpp
// brick_game/snake/view/view.cpp brick_game/snake/controller/controller.cpp
// brick_game/snake/model/model.cpp -lQt6Core -lQt6Gui -lQt6Widgets -o
// snake_game -g