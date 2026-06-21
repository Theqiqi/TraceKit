#include "ProcessPage.h"
#include <QHeaderView> // Add this include

namespace tracekit::gui {

    ProcessPage::ProcessPage(QWidget* parent)
        : QWidget(parent),
        tableView(new QTableView(this)),
        viewModel(new ProcessViewModel(this))
    {
        // 绑定 ViewModel
        tableView->setModel(viewModel);

        // 表格属性
        tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
        tableView->setSelectionMode(QAbstractItemView::SingleSelection);
        tableView->setEditTriggers(QAbstractItemView::NoEditTriggers);
        tableView->horizontalHeader()->setStretchLastSection(true);

        // 布局
        auto* layout = new QVBoxLayout(this);
        layout->addWidget(tableView);
        setLayout(layout);
    }

} // namespace tracekit::gui
