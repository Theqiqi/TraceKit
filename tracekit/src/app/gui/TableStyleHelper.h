#pragma once
#include <QTableView>
#include <QHeaderView>
#include "MultiLineTooltipDelegate.h"

namespace tracekit::gui {

    class TableStyleHelper {
    public:
        static void applyProcessColumns(QTableView* tableView) {
            auto* header = tableView->horizontalHeader();

            // 允许用户拖动列宽
            header->setSectionResizeMode(QHeaderView::Interactive);

            // Name：稍微宽一点
            header->setSectionResizeMode(0, QHeaderView::Fixed);
            tableView->setColumnWidth(0, 180);

            // PID / PPID / CPU / Threads / Priority：固定宽度
            header->setSectionResizeMode(1, QHeaderView::Fixed);
            tableView->setColumnWidth(1, 80);

            header->setSectionResizeMode(2, QHeaderView::Fixed);
            tableView->setColumnWidth(2, 80);

            header->setSectionResizeMode(3, QHeaderView::Fixed);
            tableView->setColumnWidth(3, 80);

            header->setSectionResizeMode(5, QHeaderView::Fixed);
            tableView->setColumnWidth(5, 80);

            header->setSectionResizeMode(7, QHeaderView::Fixed);
            tableView->setColumnWidth(7, 80);

            // Memory
            header->setSectionResizeMode(4, QHeaderView::Fixed);
            tableView->setColumnWidth(4, 100);

            // Path：固定宽度
            header->setSectionResizeMode(6, QHeaderView::Fixed);
            tableView->setColumnWidth(6, 260);

            // 所有列启用多行 tooltip + 尾部截断
            tableView->setItemDelegate(new MultiLineTooltipDelegate(tableView));

            // 滚动条策略
            tableView->setHorizontalScrollMode(QAbstractItemView::ScrollPerPixel);
            tableView->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
        }
    };

} // namespace tracekit::gui
