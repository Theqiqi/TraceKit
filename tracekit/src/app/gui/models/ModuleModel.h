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
              path(QString::fromStdWString(info.path)),
              version() // 待异步填充（Step 2+）
        {
        }

        QString   name;
        uintptr_t base;
        size_t    size;
        QString   path;
        QString   version;
    };

} // namespace tracekit::gui
