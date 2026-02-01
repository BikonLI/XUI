#include "Example.h"
#include <QtWidgets/QApplication>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    Example window;
    window.show();
    return app.exec();
}
