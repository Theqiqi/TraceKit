#include "mainwindow.h"
#include "pages/ProcessPage.h"
#include <QMenuBar>

namespace tracekit {

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
{

    QTabWidget* tabs = new QTabWidget(this);
    tabs->addTab(new tracekit::gui::ProcessPage(), "Processes");
    setCentralWidget(tabs);

    setCentralWidget(tabs);

    resize(1024, 768);
    setMinimumSize(800, 600);
}

MainWindow::~MainWindow()
{
}




} // namespace tracekit
