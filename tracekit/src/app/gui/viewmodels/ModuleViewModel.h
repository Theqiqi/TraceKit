#pragma once
#include <QAbstractTableModel>
#include <vector>
#include "models/ModuleModel.h"
#include "session/SessionTypes.h"

namespace tracekit::gui {

    class ModuleViewModel : public QAbstractTableModel
    {
        Q_OBJECT

    public:
        explicit ModuleViewModel(QObject* parent = nullptr);

        // Qt Model interface
        int rowCount(const QModelIndex& parent = QModelIndex()) const override;
        int columnCount(const QModelIndex& parent = QModelIndex()) const override;
        QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;
        QVariant headerData(int section, Qt::Orientation orientation, int role) const override;

        // 绑定 Session 并加载模块列表
        void setSession(tracekit::Win32Session* session);
        void refresh();

        // 右键菜单辅助 getter
        QString modulePath(int row) const;
        uintptr_t moduleBase(int row) const;

    private:
        tracekit::Win32Session* m_session = nullptr;
        std::vector<ModuleModel> m_modules;
    };

} // namespace tracekit::gui
