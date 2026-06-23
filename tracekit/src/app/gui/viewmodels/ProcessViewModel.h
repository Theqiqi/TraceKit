#pragma once
#include <QAbstractTableModel>
#include <vector>
#include <cstdint>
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

    signals:
        // 后台线程通过此信号将详情数据传回主线程，避免直接访问 processes
        void detailReady(uint32_t pid, size_t memory, double cpu, uint32_t priority, const QString& path, QPixmap icon);

    private slots:
        // 在主线程根据 PID 查找行号并更新数据
        void applyDetail(uint32_t pid, size_t memory, double cpu, uint32_t priority, const QString& path, QPixmap icon);

    private:
        std::vector<ProcessModel> processes;
        bool m_refreshing = false;  // 防止并发刷新
        QSet<uint32_t> m_detailRequested;  // 已请求过详情的 PID，避免重复排任务

        // 增量 diff 刷新（保留排序/选中，不闪烁）
        void applyBasicList(const std::vector<ProcessBasicInfo>& basics);
        void updateDetails(const std::vector<ProcessBasicInfo>& basics);

        // 将 ProcessAccessor::Query() 返回的原始图标像素转换为 QPixmap
        static QPixmap iconDataToPixmap(const std::vector<uint8_t>& data,
                                         int width, int height);
    };

} // namespace tracekit::gui
