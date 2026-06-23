#pragma once
#include <QStyledItemDelegate>
#include <QHelpEvent>
#include <QToolTip>
#include <QAbstractItemView>

namespace tracekit::gui {

    /// 通用 Delegate：表格内尾部截断 + 鼠标悬停显示完整多行 tooltip
    class MultiLineTooltipDelegate : public QStyledItemDelegate {
    public:
        using QStyledItemDelegate::QStyledItemDelegate;

        void initStyleOption(QStyleOptionViewItem* option,
                             const QModelIndex& index) const override
        {
            QStyledItemDelegate::initStyleOption(option, index);

            // 表格内强制尾部截断（而非 Qt 默认的中间截断）
            option->textElideMode = Qt::ElideRight;

            // Name 列前加信息图标
            if (index.column() == 0) {
                option->text = QStringLiteral("\U0001F6C8  %1").arg(option->text);
            }
        }

        bool helpEvent(QHelpEvent* event, QAbstractItemView* view,
                       const QStyleOptionViewItem& option,
                       const QModelIndex& index) override
        {
            if (event->type() == QEvent::ToolTip && index.isValid()) {
                QString tooltip = index.data(Qt::DisplayRole).toString();

                // Name 列（col 0）：tooltip 显示 name: + path:
                if (index.column() == 0) {
                    QString path = index.sibling(index.row(), 6).data(Qt::DisplayRole).toString();
                    tooltip = QStringLiteral("name: %1\npath:\n%2").arg(tooltip, path);
                }

                if (!tooltip.isEmpty()) {
                    QToolTip::showText(event->globalPos(), wrapText(tooltip, 60), view);
                    return true;
                }
            }
            return QStyledItemDelegate::helpEvent(event, view, option, index);
        }

    private:
        /// 按约 maxCharsPerLine 个字符自动换行（在空格或路径分隔符处换行）
        QString wrapText(const QString& text, int maxCharsPerLine) const
        {
            QString result;
            int count = 0;

            for (QChar c : text) {
                result.append(c);
                count++;

                if (count >= maxCharsPerLine && (c == ' ' || c == '/' || c == '\\')) {
                    result.append('\n');
                    result.append(c);
                    count = 0;
                    continue;
                }
            }
            return result;
        }
    };

} // namespace tracekit::gui
