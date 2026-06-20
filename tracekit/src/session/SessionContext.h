#pragma once
#include "accessor/MemoryAccessor.h"
#include "accessor/ProcessAccessor.h"
#include "accessor/PageAccessor.h"


namespace tracekit {

template<class Runtime> class MemoryAccessor;
template<class Runtime> class ProcessAccessor;
template<class Runtime> class PageAccessor;

template<class Runtime>
class SessionContext {
public:
    MemoryAccessor<Runtime>* memory = nullptr;
    ProcessAccessor<Runtime>* process = nullptr;
    PageAccessor<Runtime>* page = nullptr;

    MemoryAccessor<Runtime>& Memory() { return *memory; }
    ProcessAccessor<Runtime>& Process() { return *process; }
    PageAccessor<Runtime>& Page() { return *page; }
};

} // namespace tracekit
