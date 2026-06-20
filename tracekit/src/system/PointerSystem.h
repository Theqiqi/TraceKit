#pragma once
#include <cstdint>
#include <vector>

#include "component/PointerComponent.h"
#include "service/PointerService.h"
#include "session/SessionContext.h"

namespace tracekit {

template<class Runtime>
class PointerSystem {
public:
    explicit PointerSystem(SessionContext<Runtime>& ctx)
        : ctx_(ctx) {
    }

    bool Resolve(PointerComponent& comp) {
        auto& mem = ctx_.Memory();
        auto chain = PointerService::ComputeAddressChain(comp);

        uintptr_t current = comp.base;

        for (uintptr_t addrWithOffset : chain) {
            uint64_t ptrValue = 0;
            if (!mem.Read(current, ptrValue)) {
                comp.valid = false;
                comp.result = 0;
                return false;
            }
            uintptr_t offset = addrWithOffset - current;
            current = static_cast<uintptr_t>(ptrValue) + offset;
        }

        comp.result = current;
        comp.valid = true;
        return true;
    }

    template<typename T>
    bool Read(PointerComponent& comp, T& out) {
        if (!comp.valid)
            if (!Resolve(comp))
                return false;
        return ctx_.Memory().Read(comp.result, out);
    }

    template<typename T>
    bool Write(PointerComponent& comp, const T& value) {
        if (!comp.valid)
            if (!Resolve(comp))
                return false;
        return ctx_.Memory().Write(comp.result, value);
    }

private:
    SessionContext<Runtime>& ctx_;
};

} // namespace tracekit
