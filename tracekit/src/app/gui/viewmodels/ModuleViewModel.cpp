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
        return 6;
    }

    QVariant ModuleViewModel::data(const QModelIndex& index, int role) const
    {
        if (!index.isValid() || role != Qt::DisplayRole)
            return {};

        const auto& m = m_modules[index.row()];

        switch (index.column()) {
        case 0: return index.row();
        case 1: return m.name;
        case 2: return QString("0x%1").arg(m.base, 0, 16).toUpper();
        case 3: return QString("0x%1").arg(m.size, 0, 16).toUpper();
        case 4: return m.path;
        case 5: return m.version;
        }
        return {};
    }

    QVariant ModuleViewModel::headerData(int section, Qt::Orientation orientation, int role) const
    {
        if (orientation == Qt::Horizontal && role == Qt::DisplayRole) {
            switch (section) {
            case 0: return "Index";
            case 1: return "Name";
            case 2: return "Base";
            case 3: return "Size";
            case 4: return "Path";
            case 5: return "Version";
            }
        }
        return {};
    }

    void ModuleViewModel::setSession(tracekit::Session* session)
    {
        m_session = session;
        refresh();   // ← 自动刷新
    }

    QString ModuleViewModel::modulePath(int row) const
    {
        return (row >= 0 && row < static_cast<int>(m_modules.size()))
            ? m_modules[row].path
            : QString();
    }

    uintptr_t ModuleViewModel::moduleBase(int row) const
    {
        return (row >= 0 && row < static_cast<int>(m_modules.size()))
            ? m_modules[row].base
            : 0;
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

        // 填充版本号
        auto& mod = m_session->Ctx().Module();
        for (auto& m : m_modules) {
            std::wstring ver;
            if (mod.GetModuleVersion(m.name.toStdWString(), ver))
                m.version = QString::fromStdWString(ver);
        }

        if (!m_modules.empty()) {
            emit dataChanged(
                index(0, 0),
                index(static_cast<int>(m_modules.size()) - 1, 5)
            );
        }
    }

} // namespace tracekit::gui
