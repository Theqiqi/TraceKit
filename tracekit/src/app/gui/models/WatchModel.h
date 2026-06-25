#pragma once
#include <QString>
#include <QVector>

namespace tracekit::gui {

    struct WatchModel {
        bool active = true;

        QString description;      // 用户描述
        QString address;          // 显示用地址
        QString type;             // int/float/double/ptr 等
        QString value;            // 显示用值

        bool hex = true;          // 显示格式
        bool isSigned = false;    // 是否有符号

        uintptr_t baseAddr = 0;   // 基址（用于计算）
        QVector<uintptr_t> chain; // 指针链
    };

} // namespace tracekit::gui
