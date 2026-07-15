#pragma once
#include <QTableView>
#include <QHeaderView>
#include "MultiLineTooltipDelegate.h"

namespace tracekit::gui {

    class TableStyleHelper {
    public:
        static void applyProcessColumns(QTableView* tableView) {
            auto* header = tableView->horizontalHeader();

            // 禁用最后一列自动撑满（避免 Path 列强制扩展）
            header->setStretchLastSection(false);

            // Name：可拖动，默认宽度 200，最小 80（避免 ResizeToContents 阻止拖动）
            header->setSectionResizeMode(0, QHeaderView::Interactive);
            tableView->setColumnWidth(0, 200);
            header->setMinimumSectionSize(80);

            // PID / PPID / CPU / Threads / Priority：可拖动，有默认宽度
            header->setSectionResizeMode(1, QHeaderView::Interactive);
            tableView->setColumnWidth(1, 80);

            header->setSectionResizeMode(2, QHeaderView::Interactive);
            tableView->setColumnWidth(2, 80);

            header->setSectionResizeMode(3, QHeaderView::Interactive);
            tableView->setColumnWidth(3, 80);

            header->setSectionResizeMode(5, QHeaderView::Interactive);
            tableView->setColumnWidth(5, 80);

            header->setSectionResizeMode(7, QHeaderView::Interactive);
            tableView->setColumnWidth(7, 80);

            // Memory：可拖动
            header->setSectionResizeMode(4, QHeaderView::Interactive);
            tableView->setColumnWidth(4, 100);

            // Path：可拖动，默认宽一点，但不强制撑满
            header->setSectionResizeMode(6, QHeaderView::Interactive);
            tableView->setColumnWidth(6, 300);

            // 所有列启用多行 tooltip + 尾部截断
            tableView->setItemDelegate(new MultiLineTooltipDelegate(tableView));

            // 滚动条策略
            tableView->setHorizontalScrollMode(QAbstractItemView::ScrollPerPixel);
            tableView->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
        }

        // ============================
        // Watch Page Columns
        // ============================
        static void applyWatchColumns(QTableView* tableView)
        {
            auto* header = tableView->horizontalHeader();

            // 行高
            tableView->verticalHeader()->setDefaultSectionSize(24);
            tableView->verticalHeader()->setVisible(false);

            // 默认样式
            tableView->setStyleSheet("");

            // 关键：让所有列看起来等比例扩展
            header->setSectionResizeMode(QHeaderView::Stretch);

            // 但我们仍然允许手动调整宽度
            // 所以把每列设置为 Interactive（Stretch 会被覆盖）
            for (int i = 0; i < 5; ++i)
                header->setSectionResizeMode(i, QHeaderView::Interactive);

            // 默认宽度（初始比例）
            tableView->setColumnWidth(0, 40);   // Active
            tableView->setColumnWidth(1, 200);  // Description
            tableView->setColumnWidth(2, 150);  // Address
            tableView->setColumnWidth(3, 100);  // Type
            tableView->setColumnWidth(4, 150);  // Value

            // 让最后一列自动填满剩余空间（保持等比例效果）
            header->setStretchLastSection(true);

            // tooltip delegate
            tableView->setItemDelegate(new MultiLineTooltipDelegate(tableView));

            tableView->setHorizontalScrollMode(QAbstractItemView::ScrollPerPixel);
            tableView->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
        }







        // ============================
        // Module Page Columns
        // ============================
        static void applyModuleColumns(QTableView* tableView)
        {
            auto* header = tableView->horizontalHeader();

            // 0: Index — 可拖动，有默认宽度
            header->setSectionResizeMode(0, QHeaderView::Interactive);
            tableView->setColumnWidth(0, 60);

            // 1: Name — 可拖动
            header->setSectionResizeMode(1, QHeaderView::Interactive);
            tableView->setColumnWidth(1, 200);

            // 2: Base — 可拖动
            header->setSectionResizeMode(2, QHeaderView::Interactive);
            tableView->setColumnWidth(2, 140);

            // 3: Size — 可拖动
            header->setSectionResizeMode(3, QHeaderView::Interactive);
            tableView->setColumnWidth(3, 120);

            // 4: Path — 填满剩余空间
            header->setSectionResizeMode(4, QHeaderView::Stretch);

            // 5: Version — 可拖动
            header->setSectionResizeMode(5, QHeaderView::Interactive);
            tableView->setColumnWidth(5, 120);

            // 启用多行 tooltip + 尾部截断
            tableView->setItemDelegate(new MultiLineTooltipDelegate(tableView));

            // 滚动条策略
            tableView->setHorizontalScrollMode(QAbstractItemView::ScrollPerPixel);
            tableView->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
        }
    };

} // namespace tracekit::gui
