#pragma once
#include <QWidget>
#include <QTableView>
#include <QVBoxLayout>
#include <QSortFilterProxyModel>
#include "viewmodels/ModuleViewModel.h"

namespace tracekit::gui {

    class ModulePage : public QWidget
    {
        Q_OBJECT

    public:
        explicit ModulePage(QWidget* parent = nullptr);

        /// 绑定 Session 并刷新模块列表
        void setSession(tracekit::Win32Session* session);

    private:
        void setupTable();

        QTableView* tableView = nullptr;
        ModuleViewModel* viewModel = nullptr;
        QSortFilterProxyModel* proxyModel = nullptr;
    };

} // namespace tracekit::gui
