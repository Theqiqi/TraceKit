#include "service/PointerService.h"

namespace tracekit {

std::vector<uintptr_t> PointerService::ComputeAddressChain(const PointerComponent& comp) {
    std::vector<uintptr_t> chain;
    chain.reserve(comp.offsets.size());

    uintptr_t current = comp.base;

    for (int off : comp.offsets) {
        current += static_cast<intptr_t>(off);  // base + offset
        chain.push_back(current);
    }

    return chain;
}

} // namespace tracekit
