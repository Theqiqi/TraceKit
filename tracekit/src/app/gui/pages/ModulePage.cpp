#include "ModulePage.h"
#include <QHeaderView>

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

        auto* header = tableView->horizontalHeader();
        header->setStretchLastSection(true);

        // Name: 可拖动，默认宽度
        header->setSectionResizeMode(0, QHeaderView::Interactive);
        tableView->setColumnWidth(0, 160);

        // Base: 可拖动
        header->setSectionResizeMode(1, QHeaderView::Interactive);
        tableView->setColumnWidth(1, 120);

        // Size: 可拖动
        header->setSectionResizeMode(2, QHeaderView::Interactive);
        tableView->setColumnWidth(2, 100);

        // Path: 最后一列填满剩余空间
        header->setSectionResizeMode(3, QHeaderView::Stretch);

        tableView->setHorizontalScrollMode(QAbstractItemView::ScrollPerPixel);
        tableView->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    }

    void ModulePage::setSession(tracekit::Win32Session* session)
    {
        viewModel->setSession(session);
        viewModel->refresh();
    }

} // namespace tracekit::gui
