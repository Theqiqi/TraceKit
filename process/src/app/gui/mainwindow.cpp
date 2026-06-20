#include "mainwindow.h"

#include <QMenuBar>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
{


    resize(1024, 768);
    setMinimumSize(800, 600);
}

MainWindow::~MainWindow()
{
}

