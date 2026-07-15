#include "HexPage.h"
#include <QHeaderView>
#include <QResizeEvent>

namespace tracekit::gui {

    HexPage::HexPage(QWidget* parent) : QWidget(parent) {
        viewModel = new HexViewModel(this);
        table = new QTableWidget(this);
        table->setColumnCount(3);
        table->setHorizontalHeaderLabels({ "Address", "Hex", "ASCII" });
        table->verticalHeader()->setVisible(false);
        table->setEditTriggers(QAbstractItemView::NoEditTriggers);

        // ==================== 修复 Bug：配置表头使其填满整个窗口 ====================
        auto* header = table->horizontalHeader();

        // 1. Address 列：可手动拖动，给定固定初始宽度
        header->setSectionResizeMode(0, QHeaderView::Interactive);
        table->setColumnWidth(0, 140);

        // 2. Hex 列：核心数据列，直接拉伸填满剩余的所有窗口空间
        header->setSectionResizeMode(1, QHeaderView::Stretch);

        // 3. ASCII 列：可手动拖动，给定固定初始宽度
        header->setSectionResizeMode(2, QHeaderView::Interactive);
        table->setColumnWidth(2, 160);

        // 额外优化：如果最后一列不希望留白，也可以开启此项（当前方案 Hex 已经填满，此项非必须，但可作双保险）
        header->setStretchLastSection(false);
        // ========================================================================

        auto* layout = new QVBoxLayout(this);
        // 确保布局本身的边距清零，防止最外层有一圈白边
        layout->setContentsMargins(0, 0, 0, 0);
        layout->addWidget(table);
        setLayout(layout);

        connect(viewModel, &HexViewModel::updated, this, &HexPage::render);
    }

    void HexPage::jumpTo(uintptr_t addr) {
        viewModel->setAddress(addr);
    }

    void HexPage::jumpToAddress(uintptr_t addr) {
        viewModel->setAddress(addr);
    }

    void HexPage::resizeEvent(QResizeEvent* event) {
        QWidget::resizeEvent(event);

        int rowHeight = table->rowHeight(0);
        if (rowHeight <= 0) rowHeight = 26;

        int availableHeight = table->viewport()->height();
        int visibleLines = availableHeight / rowHeight;

        if (visibleLines > 0) {
            viewModel->setVisibleLines(visibleLines + 1);
        }
    }

    void HexPage::render() {
        const auto& rows = viewModel->rows();
        table->setRowCount(static_cast<int>(rows.size()));
        for (int i = 0; i < static_cast<int>(rows.size()); ++i) {
            table->setItem(i, 0, new QTableWidgetItem(rows[i].address));
            table->setItem(i, 1, new QTableWidgetItem(rows[i].hex));
            table->setItem(i, 2, new QTableWidgetItem(rows[i].ascii));
        }
    }

} // namespace tracekit::gui
