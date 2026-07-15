#pragma once
#include <string>
#include <cstdint>

namespace tracekit {
    struct ProcessBasicInfo {
        std::wstring name;
        uint32_t pid;
        uint32_t parentPid;
        uint32_t threadCount;
    };

    struct ProcessInfo {
        std::wstring name;
        uint32_t pid;
        uint32_t parentPid;
        size_t memory;
        double cpu;
        uint32_t threadCount;
        uint32_t priority;
        std::wstring path;

        // 原始图标像素数据 (BGRA, 32-bit)。由 Runtime 层提取，
        // GUI 层负责转换为 QPixmap。不包含任何 Qt 头文件。
        std::vector<uint8_t> iconData;
        int iconWidth  = 0;
        int iconHeight = 0;
    };


} // namespace tracekit
