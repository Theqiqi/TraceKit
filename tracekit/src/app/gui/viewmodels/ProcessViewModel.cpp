#include "ProcessViewModel.h"
#include "session/SessionTypes.h"
#include "infra/LogService.h"

#include <QtConcurrent>
#include <QThreadPool>
#include <QHash>
#include <QSet>
#include <windows.h>

namespace tracekit::gui {

    ProcessViewModel::ProcessViewModel(QObject* parent)
        : QAbstractTableModel(parent)
    {
        // 限制并发线程数，防止线程风暴拖慢系统
        QThreadPool::globalInstance()->setMaxThreadCount(8);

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
        // 防止并发刷新
        if (m_refreshing) {
            LOG_INFO(L"Process refresh skipped - previous refresh still in progress");
            return;
        }
        m_refreshing = true;

        auto t0 = GetTickCount64();

        tracekit::Win32Runtime rt;
        auto basics = rt.ListProcessesBasic();

        // 增量 diff 更新（不重建 model，不闪烁）
        applyBasicList(basics);

        // 异步查询详情（每个进程一个后台任务，并行执行）
        updateDetails(basics);

        auto t1 = GetTickCount64();
        LOG_INFO(L"Process refresh cost=" + std::to_wstring(t1 - t0)
                 + L" ms, count=" + std::to_wstring(basics.size()));

        m_refreshing = false;
    }

    void ProcessViewModel::applyBasicList(const std::vector<ProcessBasicInfo>& basics) {
        // 1. 构建 PID → row 映射（当前列表）
        QHash<uint32_t, int> oldIndex;
        for (int i = 0; i < static_cast<int>(processes.size()); ++i)
            oldIndex[processes[i].pid] = i;

        // 2. 新 PID 集合
        QSet<uint32_t> newPids;
        for (const auto& b : basics)
            newPids.insert(b.pid);

        // 3. 更新仍存在的进程的基本信息（threadCount / name 等）
        // 必须在删除之前执行，否则 oldIndex 中的行号会失效
        for (const auto& b : basics) {
            auto it = oldIndex.find(b.pid);
            if (it != oldIndex.end()) {
                int row = it.value();
                auto& proc = processes[row];
                bool changed = false;
                auto newName = QString::fromStdWString(b.name);
                if (proc.name != newName) { proc.name = std::move(newName); changed = true; }
                if (proc.parentPid != b.parentPid) { proc.parentPid = b.parentPid; changed = true; }
                if (proc.threadCount != b.threadCount) { proc.threadCount = b.threadCount; changed = true; }
                if (changed) {
                    QModelIndex tl = index(row, 0);
                    QModelIndex br = index(row, columnCount() - 1);
                    emit dataChanged(tl, br);
                }
            }
        }

        // 4. 删除已退出的进程（倒序，避免索引偏移）
        for (int row = static_cast<int>(processes.size()) - 1; row >= 0; --row) {
            if (!newPids.contains(processes[row].pid)) {
                m_detailRequested.remove(processes[row].pid); // 释放 PID 槽位，允许回收后重新查询
                beginRemoveRows(QModelIndex(), row, row);
                processes.erase(processes.begin() + row);
                endRemoveRows();
            }
        }

        // 5. 添加新进程
        for (const auto& b : basics) {
            if (!oldIndex.contains(b.pid)) {
                ProcessModel m;
                m.pid = b.pid;
                m.name = QString::fromStdWString(b.name);
                m.parentPid = b.parentPid;
                m.threadCount = b.threadCount;
                m.memory = 0;
                m.cpu = 0.0;
                m.priority = 0;

                int row = static_cast<int>(processes.size());
                beginInsertRows(QModelIndex(), row, row);
                processes.push_back(std::move(m));
                endInsertRows();
            }
        }
    }

    void ProcessViewModel::updateDetails(const std::vector<ProcessBasicInfo>& basics) {
        for (const auto& b : basics) {
            if (b.pid == 0) continue;
            if (m_detailRequested.contains(b.pid)) continue; // 已查过一次，不重复排任务

            m_detailRequested.insert(b.pid);

            // 每个进程一个独立后台任务，使用固定线程池（最多 8 并发）
            QtConcurrent::run(QThreadPool::globalInstance(), [this, b]() {
                tracekit::Win32Session session(b.pid);
                auto& procAccessor = session.Ctx().Process();

                ProcessInfo info;
                info.pid = b.pid;

                if (procAccessor.Query(info)) {
                    emit detailReady(info.pid, info.memory, info.cpu, info.priority,
                                     QString::fromStdWString(info.path));
                } else {
                    // Query 失败也发信号，UI 至少显示 "N/A" 标记
                    LOG_WARN(L"Failed to query detail for PID=" + std::to_wstring(b.pid));
                    emit detailReady(b.pid, 0, 0.0, 0, QStringLiteral("N/A"));
                }
            });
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
            // 同时清理 detailRequested，防止 PID 回收后被永久屏蔽
            m_detailRequested.remove(pid);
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
