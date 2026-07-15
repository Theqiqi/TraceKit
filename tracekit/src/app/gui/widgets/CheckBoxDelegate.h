#pragma once
#include <QStyledItemDelegate>
#include <QApplication>
#include <QStyle>
#include <QStyleOptionButton>
#include <QPainter>

class CheckBoxDelegate : public QStyledItemDelegate
{
public:
    using QStyledItemDelegate::QStyledItemDelegate;

    void paint(QPainter* painter,
        const QStyleOptionViewItem& option,
        const QModelIndex& index) const override
    {
        bool checked = index.model()->data(index, Qt::CheckStateRole).toInt() == Qt::Checked;

        QStyleOptionButton checkBoxOption;
        checkBoxOption.state |= QStyle::State_Enabled;
        checkBoxOption.state |= checked ? QStyle::State_On : QStyle::State_Off;

        // 计算 checkbox 的矩形
        QRect boxRect = QApplication::style()->subElementRect(
            QStyle::SE_CheckBoxIndicator, &checkBoxOption);

        // 居中
        checkBoxOption.rect = QRect(
            option.rect.x() + (option.rect.width() - boxRect.width()) / 2,
            option.rect.y() + (option.rect.height() - boxRect.height()) / 2,
            boxRect.width(),
            boxRect.height()
        );

        QApplication::style()->drawControl(QStyle::CE_CheckBox, &checkBoxOption, painter);
    }

    bool editorEvent(QEvent* event,
        QAbstractItemModel* model,
        const QStyleOptionViewItem&,
        const QModelIndex& index) override
    {
        if (event->type() == QEvent::MouseButtonRelease ||
            event->type() == QEvent::MouseButtonDblClick)
        {
            Qt::CheckState state =
                (model->data(index, Qt::CheckStateRole).toInt() == Qt::Checked)
                ? Qt::Unchecked : Qt::Checked;

            model->setData(index, state, Qt::CheckStateRole);
            return true;
        }
        return false;
    }
};
