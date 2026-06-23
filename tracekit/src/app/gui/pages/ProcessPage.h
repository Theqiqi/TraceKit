#pragma once
#include <QWidget>
#include <QTableView>
#include <QVBoxLayout>
#include <QComboBox>
#include <QLineEdit>
#include <QSortFilterProxyModel>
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
        QComboBox* filterColumnCombo = nullptr;
        QLineEdit* filterEdit = nullptr;
        QSortFilterProxyModel* proxyModel = nullptr;
    };

} // namespace tracekit::gui
