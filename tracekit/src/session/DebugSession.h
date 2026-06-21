#pragma once

#include <windows.h>

#include "accessor/MemoryAccessor.h"
#include "accessor/ProcessAccessor.h"
#include "accessor/ModuleAccessor.h"
#include "accessor/PageAccessor.h"

#include "session/SessionContext.h"

#include "system/PointerSystem.h"
#include "system/HexSystem.h"
#include "system/ModuleSystem.h"

namespace tracekit {

    template<class Runtime>
    class DebugSession {
    public:
        using Context = SessionContext<Runtime>;

        explicit DebugSession(std::uint32_t pid)
            : runtime_(),
            mem_(runtime_),
            process_(runtime_),
            module_(runtime_),
            page_(runtime_),
            pointerSystem_(ctx_),
            hexSystem_(ctx_),
            moduleSystem_(ctx_)
        {
            runtime_.Initialize(pid);

            ctx_.memory = &mem_;
            ctx_.process = &process_;
            ctx_.module = &module_;
            ctx_.page = &page_;
        }

        ~DebugSession() {
            runtime_.Shutdown();
        }

        Context& Ctx() { return ctx_; }

        PointerSystem<Runtime>& Pointer() { return pointerSystem_; }
        HexSystem<Runtime>& Hex()     { return hexSystem_; }
        ModuleSystem<Runtime>& Module() { return moduleSystem_; }

    private:
        Runtime runtime_;

        MemoryAccessor<Runtime>  mem_;
        ProcessAccessor<Runtime> process_;
        ModuleAccessor<Runtime>  module_;
        PageAccessor<Runtime>    page_;

        Context ctx_;

        PointerSystem<Runtime> pointerSystem_;
        HexSystem<Runtime>     hexSystem_;
        ModuleSystem<Runtime>  moduleSystem_;
    };

} // namespace tracekit
