#pragma once
#include <windows.h>
#include <tlhelp32.h>
#include <cstdint>
#include <string>
#include <vector>

#include "component/ProcessInfo.h"
#include "component/ModuleInfo.h"
#include "component/PageComponent.h"

namespace tracekit {

    class Win32Runtime {
    public:
        Win32Runtime();
        ~Win32Runtime();

        // lifecycle
        bool Initialize(DWORD pid);
        void Shutdown();

        HANDLE Handle() const { return handle_; }
        DWORD  Pid()    const { return pid_; }

        // memory
        bool DoReadRaw(uintptr_t addr, void* buf, size_t size);
        bool DoWriteRaw(uintptr_t addr, const void* buf, size_t size);
        bool QueryPage(uintptr_t addr, MEMORY_BASIC_INFORMATION& mbi);
        bool QueryProtection(uintptr_t addr, DWORD& protectOut);
        bool SetProtection(uintptr_t addr, size_t size, DWORD newProtect, DWORD& oldProtect);
        bool QueryPage(PageComponent& comp);
        bool DoWriteSafe(uintptr_t addr, const void* buf, size_t size);

        // process enumeration（轻量列表）
        std::vector<ProcessBasicInfo> ListProcessesBasic() const;
        static DWORD FindPidByName(const std::wstring& name);

        // icon extraction (Windows-specific, static — safe for background threads)
        // Returns raw 32-bit BGRA pixel data.  Caller converts to QPixmap in GUI layer.
        static std::vector<uint8_t> GetProcessIconData(const std::wstring& exePath,
                                                        int& outWidth, int& outHeight);

        // process atomic info（原子查询，由 ProcessAccessor 组合）
        bool GetProcessBasicInfo(DWORD pid, ProcessBasicInfo& out) const;
        bool GetProcessMemory(DWORD pid, size_t& out) const;
        bool GetProcessCpu(DWORD pid, double& out) const;
        bool GetProcessPriority(DWORD pid, uint32_t& out) const;
        bool GetProcessPath(DWORD pid, std::wstring& out) const;

        // module
        std::vector<ModuleInfo> ListModules() const;
        bool GetModuleInfo(const std::wstring& moduleName, ModuleInfo& out) const;
        uintptr_t GetModuleBase(const std::wstring& moduleName) const;

    private:
        HANDLE handle_ = nullptr;
        DWORD  pid_ = 0;

        std::vector<PROCESSENTRY32W> EnumProcessesRaw() const;
        std::vector<MODULEENTRY32W>  EnumModulesRaw() const;
    };

} // namespace tracekit
