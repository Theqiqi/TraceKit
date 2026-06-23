#pragma once
#include <QString>
#include <QPixmap>
#include "component/ProcessInfo.h"

namespace tracekit::gui {

    class ProcessModel {
    public:
        ProcessModel() = default;
        explicit ProcessModel(const ProcessInfo& info)
            : name(QString::fromStdWString(info.name)),
            pid(info.pid),
            parentPid(info.parentPid),
            cpu(info.cpu),
            memory(info.memory),
            threadCount(info.threadCount),
            path(QString::fromStdWString(info.path)),
            priority(info.priority)
        {
        }

        QString  name;
        uint32_t pid;
        uint32_t parentPid;
        double   cpu;
        quint64  memory;
        uint32_t threadCount;
        QString  path;
        uint32_t priority;
        QPixmap  icon;  // cached process icon
    };



} // namespace tracekit::gui
