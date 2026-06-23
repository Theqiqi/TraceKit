#include "ProcessViewModel.h"
#include "session/SessionTypes.h"
#include "infra/LogService.h"

#include <QtConcurrent>   // 用于后台任务
#include <QFuture>
#include <QFutureWatcher>

namespace tracekit::gui {

    ProcessViewModel::ProcessViewModel(QObject* parent)
        : QAbstractTableModel(parent)
    {
        // 后台线程通过信号将详情传回主线程
        connect(this, &ProcessViewModel::detailReady,
                this, &ProcessViewModel::applyDetail,
                Qt::QueuedConnection);

        refresh();
    }

    int ProcessViewModel::rowCount(const QModelIndex&) const {
        return static_cast<int>(processes.size());
    }

    int ProcessViewModel::columnCount(const QModelIndex&) const {
        return 8; // PID, PPID, Name, Memory, CPU, Priority, Path, ThreadCount
    }

    QVariant ProcessViewModel::data(const QModelIndex& index, int role) const {
        if (!index.isValid() || role != Qt::DisplayRole) return {};

        const auto& proc = processes[index.row()];
        switch (index.column()) {
        case 0: return proc.pid;
        case 1: return proc.parentPid;
        case 2: return proc.name;
        case 3: return static_cast<qulonglong>(proc.memory); // size_t → QVariant
        case 4: return proc.cpu;
        case 5: return proc.priority;
        case 6: return proc.path;   // Path 倒数第二列
        case 7: return proc.threadCount;
        default: return {};
        }
    }

    QVariant ProcessViewModel::headerData(int section, Qt::Orientation orientation, int role) const {
        if (orientation == Qt::Horizontal && role == Qt::DisplayRole) {
            switch (section) {
            case 0: return "PID";
            case 1: return "PPID";
            case 2: return "Name";
            case 3: return "Memory";
            case 4: return "CPU";
            case 5: return "Priority";
            case 6: return "Path";
            case 7: return "Threads";
            }
        }
        return {};
    }


    void ProcessViewModel::refresh() {
        // 防止并发刷新：上一次后台任务未完成时跳过
        if (m_refreshing) {
            LOG_INFO(L"Process refresh skipped - previous refresh still in progress");
            return;
        }
        m_refreshing = true;

        beginResetModel();
        processes.clear();

        tracekit::Win32Runtime rt;
        auto basics = rt.ListProcessesBasic();
        fillBasicInfo(basics);

        endResetModel();
        LOG_INFO(L"Process list basic info loaded, count=" + std::to_wstring(basics.size()));

        // 启动后台任务（basics 按值捕获，线程安全）
        auto future = QtConcurrent::run([this, basics]() {
            updateDetails(basics);
            });

        auto watcher = new QFutureWatcher<void>(this);
        connect(watcher, &QFutureWatcher<void>::finished, this, [this, watcher]() {
            m_refreshing = false;
            LOG_INFO(L"Process detail refresh completed");
            watcher->deleteLater();
            });
        watcher->setFuture(future);
    }

    void ProcessViewModel::fillBasicInfo(const std::vector<ProcessBasicInfo>& basics) {
        for (const auto& basic : basics) {
            ProcessModel model;
            model.pid = basic.pid;
            model.name = QString::fromStdWString(basic.name);
            model.parentPid = basic.parentPid;
            model.threadCount = basic.threadCount;
            model.memory = 0;
            model.cpu = 0.0;
            model.priority = 0;
            model.path.clear();
            processes.emplace_back(std::move(model));
        }
    }

    void ProcessViewModel::updateDetails(const std::vector<ProcessBasicInfo>& basics) {
        for (const auto& basic : basics) {
            if (basic.pid == 0) continue;

            tracekit::Win32Session session(basic.pid);
            auto& procAccessor = session.Ctx().Process();

            ProcessInfo info;
            info.pid = basic.pid;

            if (procAccessor.Query(info)) {
                LOG_INFO(L"Detailed info updated for PID=" + std::to_wstring(info.pid));
                // 通过信号将数据传回主线程，不直接访问 processes
                emit detailReady(info.pid, info.memory, info.cpu, info.priority,
                                 QString::fromStdWString(info.path));
            }
            else {
                LOG_WARN(L"Failed to query detailed info for PID=" + std::to_wstring(basic.pid));
            }
        }
    }

    void ProcessViewModel::applyDetail(uint32_t pid, size_t memory, double cpu,
                                        uint32_t priority, const QString& path) {
        // 在主线程根据 PID 查找行号
        // 注意：可能收到上一轮 refresh 残留的 detailReady 信号，
        // 此时 processes 已被新 refresh 重建——PID 查找能安全处理此情况
        int foundRow = -1;
        for (int i = 0; i < static_cast<int>(processes.size()); ++i) {
            if (processes[i].pid == pid) {
                foundRow = i;
                break;
            }
        }
        if (foundRow < 0) {
            // 进程可能已被移除（refresh 期间），安全跳过
            return;
        }

        processes[foundRow].memory = memory;
        processes[foundRow].cpu = cpu;
        processes[foundRow].priority = priority;
        processes[foundRow].path = path;

        QModelIndex topLeft = index(foundRow, 0);
        QModelIndex bottomRight = index(foundRow, columnCount() - 1);
        emit dataChanged(topLeft, bottomRight);
    }


} // namespace tracekit::gui
