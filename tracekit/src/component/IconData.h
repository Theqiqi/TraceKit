#pragma once
#include <vector>
#include <cstdint>

namespace tracekit {

    // 展开后的图标像素数据（含宽高 + BGRA 像素）
    // 无 Windows/Qt 依赖，可在任意层传递
    struct IconData {
        int width = 0;
        int height = 0;
        std::vector<uint8_t> pixels; // BGRA 32-bit, top-down DIB
    };

} // namespace tracekit
