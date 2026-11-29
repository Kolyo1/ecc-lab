#include "gui/views/MainWindow.h"
#include <QApplication>

int main(int argc, char** argv) {
    QApplication app(argc, argv);
    ecc::gui::MainWindow w;
    w.show();
    return app.exec();
}
