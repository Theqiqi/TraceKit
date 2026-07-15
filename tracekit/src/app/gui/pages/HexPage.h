#pragma once
#include <QWidget>
#include <QTableWidget>
#include <QVBoxLayout>
#include "viewmodels/HexViewModel.h"
#include "session/SessionTypes.h"   // using Session = Win32Session;

namespace tracekit::gui {

    class HexPage : public QWidget {
        Q_OBJECT
    public:
        explicit HexPage(QWidget* parent = nullptr);

        void jumpTo(uintptr_t addr);
        void jumpToAddress(uintptr_t addr);
        HexViewModel* getViewModel() const { return viewModel; };

    protected:
        void resizeEvent(QResizeEvent* event) override;

    private slots:
        void render();

    private:
        HexViewModel* viewModel = nullptr;
        QTableWidget* table = nullptr;
    };

} // namespace tracekit::gui
