#include "ModulePage.h"
#include "widgets/TableStyleHelper.h"

namespace tracekit::gui {

    ModulePage::ModulePage(QWidget* parent)
        : QWidget(parent)
    {
        viewModel = new ModuleViewModel(this);

        proxyModel = new QSortFilterProxyModel(this);
        proxyModel->setSourceModel(viewModel);
        proxyModel->setFilterCaseSensitivity(Qt::CaseInsensitive);
        proxyModel->setFilterKeyColumn(-1);

        setupTable();

        auto* layout = new QVBoxLayout(this);
        layout->addWidget(tableView);
        setLayout(layout);
    }

    void ModulePage::setupTable()
    {
        tableView = new QTableView(this);
        tableView->setModel(proxyModel);

        tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
        tableView->setSelectionMode(QAbstractItemView::SingleSelection);
        tableView->setEditTriggers(QAbstractItemView::NoEditTriggers);

        // 统一列宽布局（与 ProcessPage 风格一致，集中在 TableStyleHelper 中管理）
        TableStyleHelper::applyModuleColumns(tableView);

        // 启用排序
        tableView->setSortingEnabled(true);
        tableView->sortByColumn(0, Qt::AscendingOrder);
    }

    void ModulePage::setSession(tracekit::Win32Session* session)
    {
        viewModel->setSession(session);
        viewModel->refresh();
    }

} // namespace tracekit::gui
