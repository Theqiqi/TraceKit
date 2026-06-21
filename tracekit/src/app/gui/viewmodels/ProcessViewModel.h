#pragma once
#include <QAbstractTableModel>
#include <vector>
#include "models/ProcessModel.h"
#include "accessor/ProcessAccessor.h"
#include "session/SessionTypes.h"   // 需要 ProcessBasicInfo / ProcessInfo

namespace tracekit::gui {

    class ProcessViewModel : public QAbstractTableModel
    {
        Q_OBJECT

    public:
        explicit ProcessViewModel(QObject* parent = nullptr);

        // Qt Model 接口
        int rowCount(const QModelIndex& parent = QModelIndex()) const override;
        int columnCount(const QModelIndex& parent = QModelIndex()) const override;
        QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;
        QVariant headerData(int section, Qt::Orientation orientation, int role) const override;

        // 刷新进程列表
        void refresh();

    private:
        std::vector<ProcessModel> processes;

        // 拆分后的辅助函数
        void fillBasicInfo(const std::vector<ProcessBasicInfo>& basics);
        void updateDetails(const std::vector<ProcessBasicInfo>& basics);
        void applyDetail(int row, const ProcessInfo& info);
    };

} // namespace tracekit::gui
