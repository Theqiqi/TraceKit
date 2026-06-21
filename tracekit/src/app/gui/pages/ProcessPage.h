#pragma once
#include <QWidget>
#include <QTableView>
#include <QVBoxLayout>
#include "viewmodels/ProcessViewModel.h"

namespace tracekit::gui {

    class ProcessPage : public QWidget
    {
        Q_OBJECT

    public:
        explicit ProcessPage(QWidget* parent = nullptr);

    private:
        QTableView* tableView;
        ProcessViewModel* viewModel;
    };

} // namespace tracekit::gui
