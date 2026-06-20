#pragma once
#include <vector>
#include <string>
#include <cstdint>
#include <iomanip>
#include <sstream>
#include "component/HexComponent.h"

namespace tracekit {

class HexService {
public:
    // 将 bytes 切成 16 字节一行
    static std::vector<std::vector<uint8_t>> SplitLines(const HexComponent& comp) {
        std::vector<std::vector<uint8_t>> lines;
        size_t total = comp.bytes.size();

        for (size_t i = 0; i < total; i += 16) {
            size_t len = std::min<size_t>(16, total - i);
            lines.emplace_back(comp.bytes.begin() + i, comp.bytes.begin() + i + len);
        }

        return lines;
    }

    // 将一行 bytes 转成 hex 字符串
    static std::string ToHexString(const std::vector<uint8_t>& line) {
        std::ostringstream oss;
        for (uint8_t b : line) {
            oss << std::hex << std::setw(2) << std::setfill('0') << (int)b << " ";
        }
        return oss.str();
    }

    // 将一行 bytes 转成 ASCII 字符串
    static std::string ToAsciiString(const std::vector<uint8_t>& line) {
        std::string s;
        for (uint8_t b : line) {
            if (b >= 32 && b <= 126)
                s.push_back((char)b);
            else
                s.push_back('.');
        }
        return s;
    }
};

} // namespace tracekit
