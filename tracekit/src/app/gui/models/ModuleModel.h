#pragma once
#include <QString>
#include "component/ModuleInfo.h"

namespace tracekit::gui {

    class ModuleModel {
    public:
        ModuleModel() = default;
        explicit ModuleModel(const ModuleInfo& info)
            : name(QString::fromStdWString(info.name)),
              base(info.base),
              size(info.size),
              path(QString::fromStdWString(info.path))
        {
        }

        QString   name;
        uintptr_t base;
        size_t    size;
        QString   path;
    };

} // namespace tracekit::gui
