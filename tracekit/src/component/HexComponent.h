// Feature/Hex/HexComponent.h
#pragma once
#include <cstdint>
#include <vector>

namespace tracekit {

struct HexComponent {
    uintptr_t address = 0;
    std::vector<uint8_t> bytes;
    size_t count = 64;
};

} // namespace tracekit