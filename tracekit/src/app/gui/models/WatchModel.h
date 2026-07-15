#pragma once
#include <QString>
#include <vector>

namespace tracekit::gui {

    struct WatchModel {
        bool active = true;

        // --- UI 显示 ---
        QString description;
        QString address;
        QString type;
        QString value;

        // --- 显示格式 ---
        bool hex = true;
        bool isSigned = false;

        // --- 指针链 ---
        QString baseAddress;        // ⭐ 用户输入的基址（字符串）
        uintptr_t baseAddr = 0;     // 数值形式（用于解析）
        uintptr_t resolvedAddr = 0; // 最终地址
        std::vector<uintptr_t> chain;

        // --- String / AOB 扩展 ---
        int length = 0;
        QString encoding;
    };

} // namespace tracekit::gui
