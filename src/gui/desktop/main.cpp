#include <QApplication>

#include "tetris_adapter.h"
#include "view.h"

int main(int argc, char* argv[]) {
  QApplication app(argc, argv);

  TetrisAdapter* adapter = new TetrisAdapter();
  View view(adapter);
  view.show();

  int result = app.exec();
  delete adapter;
  return result;
}