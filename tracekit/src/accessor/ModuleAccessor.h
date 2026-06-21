#pragma once
#include <string>
#include <vector>
#include "component/ModuleInfo.h"

namespace tracekit {

    template<class Runtime>
    class ModuleAccessor {
    public:
        explicit ModuleAccessor(Runtime& rt)
            : runtime_(rt)
        {
        }

        // 列出所有模块（base + size + name + path）
        std::vector<ModuleInfo> ListModules() {
            return runtime_.ListModules();
        }

        // 获取模块基址
        uintptr_t GetModuleBase(const std::wstring& name) {
            return runtime_.GetModuleBase(name);
        }

        // 获取模块详细信息（如果 Win32Runtime 支持）
        bool GetModuleInfo(const std::wstring& name, ModuleInfo& out) {
            return runtime_.GetModuleInfo(name, out);
        }

    private:
        Runtime& runtime_;
    };

} // namespace tracekit
