#pragma once
#include <QAbstractTableModel>
#include <vector>
#include <cstdint>
#include <QHash>
#include <QSet>
#include <QPixmap>

#include "models/ProcessModel.h"
#include "session/SessionTypes.h"

namespace tracekit::gui {

    class ProcessViewModel : public QAbstractTableModel
    {
        Q_OBJECT

    public:
        explicit ProcessViewModel(QObject* parent = nullptr);

        int rowCount(const QModelIndex& parent = QModelIndex()) const override;
        int columnCount(const QModelIndex& parent = QModelIndex()) const override;
        QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;
        QVariant headerData(int section, Qt::Orientation orientation, int role) const override;

        void refresh();

    signals:
        // 后台线程返回详情（不含图标）
        void detailReady(uint32_t pid,
            size_t memory,
            double cpu,
            uint32_t priority,
            const QString& path);

        // 图标异步加载完成
        void iconLoaded(const QString& path, const QPixmap& pix);

    private slots:
        // 更新进程详情（不含图标）
        void applyDetail(uint32_t pid,
            size_t memory,
            double cpu,
            uint32_t priority,
            const QString& path);

        // 图标加载完成后更新 UI
        void applyIcon(const QString& path, const QPixmap& pix);

    private:
        std::vector<ProcessModel> processes;
        bool m_refreshing = false;
        QSet<uint32_t> m_detailRequested;
        QHash<QString, QPixmap> m_iconCache;

        void applyBasicList(const std::vector<ProcessBasicInfo>& basics);
        void updateDetails(const std::vector<ProcessBasicInfo>& basics);

        // 异步加载图标
        QPixmap loadIconForPath(const std::wstring& path);

        // 展开 HICON → QPixmap
        QPixmap expandHICON(HICON hIcon);
    };

} // namespace tracekit::gui
