#include "ModulePage.h"
#include "widgets/TableStyleHelper.h"

namespace tracekit::gui {

    ModulePage::ModulePage(QWidget* parent)
        : QWidget(parent)
    {
        viewModel = new ModuleViewModel(this);

        setupTable();

        auto* layout = new QVBoxLayout(this);
        layout->addWidget(tableView);
        setLayout(layout);
    }

    void ModulePage::setupTable()
    {
        tableView = new QTableView(this);
        tableView->setModel(viewModel);

        tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
        tableView->setSelectionMode(QAbstractItemView::SingleSelection);
        tableView->setEditTriggers(QAbstractItemView::NoEditTriggers);

        // 统一列宽布局（与 ProcessPage 风格一致，集中在 TableStyleHelper 中管理）
        TableStyleHelper::applyModuleColumns(tableView);
    }

    void ModulePage::setSession(tracekit::Win32Session* session)
    {
        viewModel->setSession(session);
        viewModel->refresh();
    }

} // namespace tracekit::gui
