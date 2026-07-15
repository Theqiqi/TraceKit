#pragma once
#include <QAbstractTableModel>
#include "viewmodels/WatchViewModel.h"

namespace tracekit::gui {

    class WatchTableModel : public QAbstractTableModel {
        Q_OBJECT
    public:
        explicit WatchTableModel(WatchViewModel* vm, QObject* parent = nullptr);

        int rowCount(const QModelIndex& parent = {}) const override;
        int columnCount(const QModelIndex& parent = {}) const override;

        QVariant data(const QModelIndex& index,
            int role = Qt::DisplayRole) const override;

        QVariant headerData(int section,
            Qt::Orientation orientation,
            int role = Qt::DisplayRole) const override;

        Qt::ItemFlags flags(const QModelIndex& index) const override;

        bool setData(const QModelIndex& index,          // ← ★ 必须声明
            const QVariant& value,
            int role = Qt::EditRole) override; // Qt 规范默认 EditRole
    public slots:
        void onUpdated();
    private slots:
        void onViewModelUpdated();

    private:
        WatchViewModel* m_vm = nullptr;
        int m_prevCount = 0;
    };


} // namespace tracekit::gui
