#pragma once
#include <vector>
#include <string>
#include <cstdint>
#include "component/HexComponent.h"

namespace tracekit {

class HexService {
public:
    static std::vector<std::vector<uint8_t>> SplitLines(const HexComponent& comp);
    static std::string ToHexString(const std::vector<uint8_t>& line);
    static std::string ToAsciiString(const std::vector<uint8_t>& line);
};

} // namespace tracekit
