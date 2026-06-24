#pragma once
#include <QWidget>
#include <QTableWidget>
#include <QVBoxLayout>
#include "viewmodels/HexViewModel.h"

namespace tracekit::gui {

class HexPage : public QWidget {
    Q_OBJECT
public:
    explicit HexPage(QWidget* parent = nullptr);

    void setSession(tracekit::Win32Session* session);
    void jumpTo(uintptr_t addr);

private slots:
    void render();

private:
    HexViewModel* viewModel = nullptr;
    QTableWidget* table = nullptr;
};

} // namespace tracekit::gui
