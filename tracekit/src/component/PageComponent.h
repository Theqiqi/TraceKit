#pragma once
#include <cstdint>

namespace tracekit {

    struct PageComponent
    {
        // 输入：要查询的地址
        uintptr_t address = 0;

        // 输出：页面基址
        uintptr_t baseAddress = 0;

        // 输出：页面大小
        size_t regionSize = 0;

        // 输出：保护属性（PAGE_READWRITE 等）
        uint32_t protect = 0;

        // 输出：状态（MEM_COMMIT / MEM_RESERVE / MEM_FREE）
        uint32_t state = 0;

        // 输出：类型（MEM_PRIVATE / MEM_IMAGE / MEM_MAPPED）
        uint32_t type = 0;
    };

} // namespace tracekit
