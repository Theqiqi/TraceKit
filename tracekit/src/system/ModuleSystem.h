#pragma once
#include <string>
#include <vector>
#include <cstdint>

#include "component/ModuleInfo.h"
#include "session/SessionContext.h"

namespace tracekit {

    template<class Runtime>
    class ModuleSystem {
    public:
        explicit ModuleSystem(SessionContext<Runtime>& ctx)
            : ctx_(ctx) {
        }

        // 快速判断某个模块是否已加载
        bool IsLoaded(const std::wstring& name) {
            return ctx_.Module().GetModuleBase(name) != 0;
        }

        // 获取主模块（通常是主可执行文件）
        ModuleInfo GetMainModule() {
            auto modules = ctx_.Module().ListModules();
            return modules.empty() ? ModuleInfo{} : modules.front();
        }

        // 把任意地址定位到所属模块
        bool ResolveAddress(uintptr_t address,
            ModuleInfo& outModule,
            uintptr_t& outRva) {
            auto modules = ctx_.Module().ListModules();
            for (auto& m : modules) {
                if (address >= m.base && (address - m.base) < m.size) {
                    outModule = m;
                    outRva = address - m.base;
                    return true;
                }
            }
            outModule = ModuleInfo{};
            outRva = 0;
            return false;
        }

    private:
        SessionContext<Runtime>& ctx_;
    };

} // namespace tracekit
