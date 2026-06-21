#include "ProcessViewModel.h"
#include "session/SessionTypes.h"
#include <QtConcurrent>   // 用于后台任务
#include <QFuture>
#include <QFutureWatcher>

namespace tracekit::gui {

    ProcessViewModel::ProcessViewModel(QObject* parent)
        : QAbstractTableModel(parent)
    {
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
        beginResetModel();
        processes.clear();

        // Step 1: 先填充轻量信息
        tracekit::Win32Runtime rt;
        auto basics = rt.ListProcessesBasic();

        for (const auto& basic : basics) {
            ProcessModel model;
            model.pid = basic.pid;
            model.name = QString::fromStdWString(basic.name);
            model.parentPid = basic.parentPid;
            model.threadCount = basic.threadCount;
            // 其他字段先置零/空
            model.memory = 0;
            model.cpu = 0.0;
            model.priority = 0;
            model.path.clear();

            processes.emplace_back(std::move(model));
        }

        endResetModel();

        // Step 2: 后台线程逐步补全详细信息
        auto future = QtConcurrent::run([this, basics]() {
            for (int row = 0; row < basics.size(); ++row) {
                const auto& basic = basics[row];
                if (basic.pid == 0) continue;

                tracekit::Win32Session session(basic.pid);
                auto& procAccessor = session.Ctx().Process();

                ProcessInfo info;
                info.pid = basic.pid;

                if (procAccessor.Query(info)) {
                    // 更新 processes[row]
                    processes[row].memory = info.memory;
                    processes[row].cpu = info.cpu;
                    processes[row].priority = info.priority;
                    processes[row].path = QString::fromStdWString(info.path);

                    // 通知 UI 这一行更新
                    QModelIndex topLeft = index(row, 0);
                    QModelIndex bottomRight = index(row, columnCount() - 1);
                    emit dataChanged(topLeft, bottomRight);
                }
            }
            });

        // 可选：用 QFutureWatcher 监控后台任务完成
        auto watcher = new QFutureWatcher<void>(this);
        connect(watcher, &QFutureWatcher<void>::finished, this, [watcher]() {
            watcher->deleteLater();
            });
        watcher->setFuture(future);
    }







} // namespace tracekit::gui
