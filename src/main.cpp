#include <QApplication>
#include "vole/MainWindow.h"

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    vole::MainWindow window;
    window.show();
    return app.exec();
}
