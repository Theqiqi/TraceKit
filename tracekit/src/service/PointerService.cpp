#include "service/PointerService.h"

namespace tracekit {

    std::vector<uintptr_t> PointerService::ComputeAddressChain(const PointerComponent& comp) {
        std::vector<uintptr_t> chain;
        chain.reserve(comp.offsets.size());

        uintptr_t current = comp.base;

        for (uintptr_t off : comp.offsets) {
            current += off;          // ★ 累加偏移
            chain.push_back(current);
        }

        return chain;
    }



} // namespace tracekit
