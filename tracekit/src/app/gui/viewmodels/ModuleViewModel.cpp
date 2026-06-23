#include "ModuleViewModel.h"

namespace tracekit::gui {

    ModuleViewModel::ModuleViewModel(QObject* parent)
        : QAbstractTableModel(parent)
    {
    }

    int ModuleViewModel::rowCount(const QModelIndex&) const {
        return static_cast<int>(m_modules.size());
    }

    int ModuleViewModel::columnCount(const QModelIndex&) const {
        return 4; // Name, Base, Size, Path
    }

    QVariant ModuleViewModel::data(const QModelIndex& index, int role) const
    {
        if (!index.isValid() || role != Qt::DisplayRole)
            return {};

        const auto& m = m_modules[index.row()];

        switch (index.column()) {
        case 0: return m.name;
        case 1: return QString("0x%1").arg(m.base, 0, 16);
        case 2: return QString::number(m.size);
        case 3: return m.path;
        }

        return {};
    }

    QVariant ModuleViewModel::headerData(int section, Qt::Orientation orientation, int role) const
    {
        if (orientation == Qt::Horizontal && role == Qt::DisplayRole) {
            switch (section) {
            case 0: return "Name";
            case 1: return "Base";
            case 2: return "Size";
            case 3: return "Path";
            }
        }
        return {};
    }

    void ModuleViewModel::setSession(tracekit::Win32Session* session)
    {
        m_session = session;
    }

    void ModuleViewModel::refresh()
    {
        if (!m_session)
            return;

        beginResetModel();
        auto raw = m_session->Ctx().Module().ListModules();
        m_modules.clear();
        m_modules.reserve(raw.size());
        for (const auto& info : raw)
            m_modules.emplace_back(info);
        endResetModel();
    }

} // namespace tracekit::gui
