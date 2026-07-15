#pragma once
#include <string>
#include <vector>
#include <cstdint>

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

        // 获取模块详细信息（如果 Runtime 支持）
        bool GetModuleInfo(const std::wstring& name, ModuleInfo& out) {
            return runtime_.GetModuleInfo(name, out);
        }

        // 获取模块版本号
        bool GetModuleVersion(const std::wstring& name, std::wstring& outVersion) {
            ModuleInfo info;
            if (!GetModuleInfo(name, info))
                return false;
            return runtime_.GetModuleVersion(info.path, outVersion);
        }

        // 判断模块是否已加载
        bool IsLoaded(const std::wstring& name) {
            return GetModuleBase(name) != 0;
        }

        // 获取主模块（通常是主可执行文件）
        ModuleInfo GetMainModule() {
            auto modules = ListModules();
            return modules.empty() ? ModuleInfo{} : modules.front();
        }

        // 地址归属模块（address → module + rva）
        bool ResolveAddress(uintptr_t address,
            ModuleInfo& outModule,
            uintptr_t& outRva)
        {
            auto modules = ListModules();

            for (auto& m : modules) {
                if (address >= m.base &&
                    (address - m.base) < m.size)
                {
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
        Runtime& runtime_;
    };

} // namespace tracekit
