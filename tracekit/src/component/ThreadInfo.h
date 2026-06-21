#pragma once
#include <cstdint>

namespace tracekit {

    // 未来扩展
    struct ThreadInfo {
        uint32_t tid = 0;
        uint32_t ownerPid = 0;
        uint32_t priority = 0;
    };

} // namespace tracekit
