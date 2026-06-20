#include "service/PointerService.h"

namespace tracekit {

    std::vector<uintptr_t> PointerService::ComputeAddressChain(const PointerComponent& comp) {
        std::vector<uintptr_t> chain;
        chain.reserve(comp.offsets.size());

        uintptr_t base = comp.base;

        for (uintptr_t off : comp.offsets) {
            chain.push_back(base + off);   // ✔ 正确：每一级都基于 base
        }

        return chain;
    }



} // namespace tracekit
