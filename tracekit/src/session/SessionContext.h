#pragma once

#include "accessor/MemoryAccessor.h"
#include "accessor/ProcessAccessor.h"
#include "accessor/ModuleAccessor.h"
#include "accessor/PageAccessor.h"

namespace tracekit {

    template<class Runtime>
    class SessionContext {
    public:
        MemoryAccessor<Runtime>* memory = nullptr;
        ProcessAccessor<Runtime>* process = nullptr;
        ModuleAccessor<Runtime>* module = nullptr;
        PageAccessor<Runtime>* page = nullptr;

        MemoryAccessor<Runtime>& Memory() { return *memory; }
        ProcessAccessor<Runtime>& Process() { return *process; }
        ModuleAccessor<Runtime>& Module() { return *module; }
        PageAccessor<Runtime>& Page() { return *page; }
    };

} // namespace tracekit
