#pragma once
#include <QWidget>
#include <QTableView>
#include <QVBoxLayout>
#include <QComboBox>
#include <QLineEdit>
#include <QSortFilterProxyModel>
#include <QTimer>
#include "viewmodels/ProcessViewModel.h"

namespace tracekit::gui {

    class ProcessPage : public QWidget
    {
        Q_OBJECT

    public:
        explicit ProcessPage(QWidget* parent = nullptr);

    protected:
        bool event(QEvent* e) override;

    private:
        void setupModels();
        void setupTable();
        void setupToolbar();
        void setupConnections();

        QTableView* tableView;
        ProcessViewModel* viewModel;
        QWidget* toolbar = nullptr;
        QComboBox* filterColumnCombo = nullptr;
        QLineEdit* filterEdit = nullptr;
        QSortFilterProxyModel* proxyModel = nullptr;
        QTimer* refreshTimer = nullptr;
        QComboBox* refreshCombo = nullptr;
    };

} // namespace tracekit::gui
