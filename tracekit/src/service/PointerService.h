#pragma once
#include <vector>
#include <cstdint>
#include "component/PointerComponent.h"

namespace tracekit {

class PointerService {
public:
    // 计算偏移链（不解引用）
    static std::vector<uintptr_t> ComputeAddressChain(const PointerComponent& comp) {
        std::vector<uintptr_t> chain;
        chain.reserve(comp.offsets.size());

        uintptr_t current = comp.base;

        for (int off : comp.offsets) {
            current += static_cast<intptr_t>(off);  // base + offset
            chain.push_back(current);
        }

        return chain;
    }
};

} // namespace tracekit
