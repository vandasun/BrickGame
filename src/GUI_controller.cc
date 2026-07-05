#include "./gui/desktop/GUI_frontend.h"

int main(int argc, char *argv[]) {
  QApplication app(argc, argv);

  my::MainWindow window;
  window.setWindowTitle("snake");
  window.show();

  return app.exec();
}