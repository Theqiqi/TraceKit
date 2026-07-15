#include "WatchTableModel.h"
#include <QColor>
#include <QVariant>


namespace tracekit::gui {

    WatchTableModel::WatchTableModel(WatchViewModel* vm, QObject* parent)
        : QAbstractTableModel(parent)
        , m_vm(vm)
    {
        connect(m_vm, &WatchViewModel::updated,
            this, &WatchTableModel::onViewModelUpdated);
    }

    int WatchTableModel::rowCount(const QModelIndex&) const
    {
        return m_vm->count();
    }

    int WatchTableModel::columnCount(const QModelIndex&) const
    {
        return 5; // Active, Description, Address, Type, Value
    }

    QVariant WatchTableModel::data(const QModelIndex& index, int role) const
    {
        if (!index.isValid())
            return {};

        int row = index.row();
        if (row < 0 || row >= m_vm->count())
            return {};

        const WatchModel& m = m_vm->item(row);

        // ============================
        // 0. Active checkbox
        // ============================
        if (index.column() == 0)
        {
            if (role == Qt::CheckStateRole)
                return m.active ? Qt::Checked : Qt::Unchecked;

            if (role == Qt::TextAlignmentRole)
                return Qt::AlignCenter;
        }

        // ============================
        // 1. Display text
        // ============================
        if (role == Qt::DisplayRole)
        {
            switch (index.column()) {
            case 1: return m.description;
            case 2: return m.address;
            case 3: return m.type;
            case 4: return m.value;
            }
        }

        // ============================
        // 2. Right alignment for Address / Value
        // ============================
        if (role == Qt::TextAlignmentRole)
        {
            return QVariant(int(Qt::AlignLeft | Qt::AlignVCenter)); // 其他全部左对齐
        }


        // ============================
        // 3. Gray color for inactive or read-failed
        // ============================
        if (role == Qt::ForegroundRole && index.column() == 4)
        {
            if (m.value == "??" || m.value == "Invalid" || m.value == "nullptr")
                return QColor("#888888");
        }

        return {};
    }

    bool WatchTableModel::setData(const QModelIndex& index,
        const QVariant& value, int role)
    {
        if (!index.isValid())
            return false;

        // Toggle checkbox
        if (index.column() == 0 && role == Qt::CheckStateRole)
        {
            m_vm->requestToggleActive(index.row());
            return true;
        }

        return false;
    }

    QVariant WatchTableModel::headerData(int section,
        Qt::Orientation orientation,
        int role) const
    {
        if (orientation == Qt::Horizontal && role == Qt::DisplayRole)
        {
            switch (section) {
            case 0: return QStringLiteral("");
            case 1: return QStringLiteral("Description");
            case 2: return QStringLiteral("Address");
            case 3: return QStringLiteral("Type");
            case 4: return QStringLiteral("Value");
            }
        }
        return {};
    }

    Qt::ItemFlags WatchTableModel::flags(const QModelIndex& index) const
    {
        if (!index.isValid())
            return Qt::NoItemFlags;

        Qt::ItemFlags f = Qt::ItemIsEnabled | Qt::ItemIsSelectable;

        // Active column is checkable
        if (index.column() == 0)
            f |= Qt::ItemIsUserCheckable;

        return f;
    }

    void WatchTableModel::onViewModelUpdated()
    {
        int newCount = m_vm->count();

        if (newCount != m_prevCount)
        {
            m_prevCount = newCount;
            beginResetModel();
            endResetModel();
        }
        else if (newCount > 0)
        {
            emit dataChanged(index(0, 0),
                index(newCount - 1, columnCount() - 1));
        }
    }
    void WatchTableModel::onUpdated()
{
    beginResetModel();
    endResetModel();
}

} // namespace tracekit::gui
