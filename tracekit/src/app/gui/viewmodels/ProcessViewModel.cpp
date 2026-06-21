#include "ProcessViewModel.h"
#include "session/SessionTypes.h"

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
        case 2: return proc.name; ;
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

        // 用 Win32Runtime 找到目标进程 PID
        // 如果只是列出所有进程，可以直接用 Session 的 Process() 接口
        tracekit::Win32Runtime rt;
        tracekit::Win32Session session(rt.Pid()); // 或者传入一个有效 pid

        auto& procAccessor = session.Ctx().Process();
        auto infos = procAccessor.ListProcesses();

        for (const auto& info : infos) {
            processes.emplace_back(info);
        }

        endResetModel();
    }


} // namespace tracekit::gui
