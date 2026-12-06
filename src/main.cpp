#include "MainWindow.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    QApplication::setApplicationName("MUX Virtual Device");
    QApplication::setOrganizationName("XMR Electronics");
    QApplication::setApplicationVersion("0.1.0");

    MainWindow window;
    window.show();
    return app.exec();
}
