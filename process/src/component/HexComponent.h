// Feature/Hex/HexComponent.h
#pragma once
#include <cstdint>
#include <vector>

struct HexComponent {
    uintptr_t address = 0;
    std::vector<uint8_t> bytes;
    size_t count = 64;
};