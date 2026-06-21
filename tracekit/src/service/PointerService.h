#pragma once
#include <vector>
#include <cstdint>
#include "component/PointerComponent.h"

namespace tracekit {

class PointerService {
public:
    static std::vector<uintptr_t> ComputeAddressChain(const PointerComponent& comp);
};

} // namespace tracekit
