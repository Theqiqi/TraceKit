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
    };


} // namespace tracekit
