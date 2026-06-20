#pragma once
#include "backend/Win32Runtime/Win32Runtime.h"
#include "accessor/MemoryAccessor.h"
#include "accessor/ProcessAccessor.h"
#include "accessor/PageAccessor.h"
#include "session/SessionContext.h"
#include "system/PointerSystem.h"
#include "system/HexSystem.h"

namespace tracekit {

class DebugSession {
public:
    using Runtime = Win32Runtime;
    using Context = SessionContext<Runtime>;

    explicit DebugSession(DWORD pid)
        : runtime_(),
        mem_(runtime_),
        process_(runtime_),
        page_(runtime_),
        pointerSystem_(ctx_),
        hexSystem_(ctx_)
    {
        runtime_.Initialize(pid);

        ctx_.memory = &mem_;
        ctx_.process = &process_;
        ctx_.page = &page_;
    }

    ~DebugSession() {
        runtime_.Shutdown();
    }

    Context& Ctx() { return ctx_; }
    PointerSystem<Runtime>& Pointer() { return pointerSystem_; }
    HexSystem<Runtime>& Hex() { return hexSystem_; }

private:
    Runtime runtime_;

    MemoryAccessor<Runtime> mem_;
    ProcessAccessor<Runtime> process_;
    PageAccessor<Runtime> page_;

    Context ctx_;

    PointerSystem<Runtime> pointerSystem_;
    HexSystem<Runtime> hexSystem_;
};

} // namespace tracekit
