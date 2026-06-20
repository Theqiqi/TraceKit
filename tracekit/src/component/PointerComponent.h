#pragma once
#include <cstdint>
#include <vector>

namespace tracekit {

struct PointerComponent {
    uintptr_t base = 0;          // 起始地址（通常是模块基址 + 偏移）
    std::vector<int> offsets;    // 每一层的偏移（int 足够）
    uintptr_t result = 0;        // 解析后的最终地址
    bool valid = false;          // 是否解析成功
};

} // namespace tracekit
