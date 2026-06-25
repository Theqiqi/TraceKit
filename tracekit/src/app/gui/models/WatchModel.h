#pragma once
#include <QString>
#include <QVector>

namespace tracekit::gui {

    struct WatchModel {
        bool active = true;

        // --- UI 显示 ---
        QString description;      // 用户描述
        QString address;          // 最终解析后的地址（0x1234...）
        QString type;             // "4 Bytes" / "String" / "Array of Byte" ...
        QString value;            // 显示用值

        // --- 显示格式 ---
        bool hex = true;          // 是否以 Hex 显示（整数/浮点）
        bool isSigned = false;    // 是否有符号（整数）

        // --- 指针链 ---
        uintptr_t baseAddr = 0;      // 基址
        uintptr_t resolvedAddr = 0;  // 解析后的最终地址（指针链遍历结果）
        std::vector<uintptr_t> chain; // 指针链偏移

        // --- String / AOB 扩展 ---
        int length = 0;           // String/AOB 的长度（0 = 使用默认）
        QString encoding;         // String 的编码（UTF-16 / UTF-8 / ANSI）
    };

} // namespace tracekit::gui
