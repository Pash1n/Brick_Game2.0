#include <QApplication>
#include <QMainWindow>

#include "brick_game/snake/controller/controller.h"
#include "brick_game/snake/view/view.h"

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