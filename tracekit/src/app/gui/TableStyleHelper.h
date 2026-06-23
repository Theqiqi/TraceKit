#pragma once
#include <QTableView>
#include <QHeaderView>

namespace tracekit::gui {

    /// 集中管理表格列宽策略，后续可扩展 ThreadPage / ModulePage 等方法
    class TableStyleHelper {
    public:
        /// 应用 ProcessPage 的列宽布局
        /// 列顺序：Name(0), PID(1), PPID(2), CPU(3), Memory(4), Threads(5), Path(6), Priority(7)
        static void applyProcessColumns(QTableView* tableView) {
            auto* header = tableView->horizontalHeader();

            // Name: 自适应内容
            header->setSectionResizeMode(0, QHeaderView::ResizeToContents);

            // PID / PPID / CPU / Threads / Priority: 固定宽度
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

            // Memory: 稍宽
            header->setSectionResizeMode(4, QHeaderView::Fixed);
            tableView->setColumnWidth(4, 100);

            // Path: 拉伸填充剩余空间
            header->setSectionResizeMode(6, QHeaderView::Stretch);
        }
    };

} // namespace tracekit::gui
