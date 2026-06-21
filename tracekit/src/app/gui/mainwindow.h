#pragma once
#include <QMainWindow>
#include <QTabWidget>
#include <memory>


namespace tracekit {

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

private:
    QTabWidget* tabs;
};

} // namespace tracekit
