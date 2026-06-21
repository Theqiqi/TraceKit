#pragma once
#include <QString>
#include "component/ProcessInfo.h"

namespace tracekit::gui {

    class ProcessModel {
    public:
        ProcessModel() = default;
        explicit ProcessModel(const ProcessInfo& info)
            : pid(info.pid),
            parentPid(info.parentPid),
            name(QString::fromStdWString(info.name)),
            memory(info.memory),
            cpu(info.cpu),
            threadCount(info.threadCount),
            priority(info.priority),
            path(QString::fromStdWString(info.path))
        {
        }

        uint32_t pid;
        uint32_t parentPid;
        QString  name;
        quint64  memory;
        double   cpu;
        uint32_t threadCount;
        uint32_t priority;
        QString  path;
    };



} // namespace tracekit::gui
