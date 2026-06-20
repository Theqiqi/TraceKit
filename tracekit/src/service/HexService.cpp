#include "service/HexService.h"

#include <iomanip>
#include <sstream>

namespace tracekit {

std::vector<std::vector<uint8_t>> HexService::SplitLines(const HexComponent& comp) {
    std::vector<std::vector<uint8_t>> lines;
    size_t total = comp.bytes.size();

    for (size_t i = 0; i < total; i += 16) {
        size_t len = std::min<size_t>(16, total - i);
        lines.emplace_back(comp.bytes.begin() + i, comp.bytes.begin() + i + len);
    }

    return lines;
}

std::string HexService::ToHexString(const std::vector<uint8_t>& line) {
    std::ostringstream oss;
    oss << std::uppercase;  // 输出大写 HEX

    for (size_t i = 0; i < line.size(); ++i) {
        if (i > 0)
            oss << " ";      // 只有前面加空格，不加尾部空格

        oss << std::hex
            << std::setw(2)
            << std::setfill('0')
            << static_cast<int>(line[i]);
    }

    return oss.str();
}




std::string HexService::ToAsciiString(const std::vector<uint8_t>& line) {
    std::string s;
    for (uint8_t b : line) {
        if (b >= 32 && b <= 126)
            s.push_back((char)b);
        else
            s.push_back('.');
    }
    return s;
}

} // namespace tracekit
