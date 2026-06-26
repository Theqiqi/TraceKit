#include "HexPage.h"
#include <QHeaderView>

namespace tracekit::gui {

    HexPage::HexPage(QWidget* parent)
        : QWidget(parent)
    {
        viewModel = new HexViewModel(this);

        table = new QTableWidget(this);
        table->setColumnCount(3);
        table->setHorizontalHeaderLabels({ "Address", "Hex", "ASCII" });
        table->verticalHeader()->setVisible(false);
        table->setEditTriggers(QAbstractItemView::NoEditTriggers);

        auto* layout = new QVBoxLayout(this);
        layout->addWidget(table);
        setLayout(layout);

        connect(viewModel, &HexViewModel::updated,
            this, &HexPage::render);
    }


    void HexPage::jumpTo(uintptr_t addr)
    {
        viewModel->setAddress(addr);
    }

    void HexPage::jumpToAddress(uintptr_t addr)
    {
        viewModel->setAddress(addr);
    }

    void HexPage::render()
    {
        const auto& rows = viewModel->rows();
        table->setRowCount(static_cast<int>(rows.size()));

        for (int i = 0; i < static_cast<int>(rows.size()); ++i) {
            table->setItem(i, 0, new QTableWidgetItem(rows[i].address));
            table->setItem(i, 1, new QTableWidgetItem(rows[i].hex));
            table->setItem(i, 2, new QTableWidgetItem(rows[i].ascii));
        }
    }

} // namespace tracekit::gui
