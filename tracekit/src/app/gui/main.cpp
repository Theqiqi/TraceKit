#include <QApplication>
#include "mainwindow.h"

using namespace tracekit;

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);

    MainWindow w;
    w.show();

    return app.exec();
}
