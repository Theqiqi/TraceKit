#pragma once
#include <QAbstractTableModel>
#include <vector>
#include "models/ModuleModel.h"
#include "session/SessionTypes.h"   // using Session = Win32Session;

namespace tracekit::gui {

    class ModuleViewModel : public QAbstractTableModel {
        Q_OBJECT

    public:
        explicit ModuleViewModel(QObject* parent = nullptr);

        int rowCount(const QModelIndex& parent = QModelIndex()) const override;
        int columnCount(const QModelIndex& parent = QModelIndex()) const override;
        QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;
        QVariant headerData(int section, Qt::Orientation orientation, int role) const override;

        // 绑定 Session 并加载模块列表
        void setSession(tracekit::Session* session);   // ← 修改
        void refresh();

        QString modulePath(int row) const;
        uintptr_t moduleBase(int row) const;

    private:
        tracekit::Session* m_session = nullptr;        // ← 修改
        std::vector<ModuleModel> m_modules;
    };

} // namespace tracekit::gui
