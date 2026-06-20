#pragma once
#include <windows.h>
#include <tlhelp32.h>
#include <cstdint>
#include <string>

namespace tracekit {

class Win32Runtime {
public:
    Win32Runtime();
    ~Win32Runtime();

    bool Initialize(DWORD pid);
    void Shutdown();

    HANDLE Handle() const;

    bool DoRead(uintptr_t addr, void* buf, size_t size);
    bool DoWrite(uintptr_t addr, const void* buf, size_t size);

    bool QueryPage(uintptr_t addr, MEMORY_BASIC_INFORMATION& mbi);
    bool QueryProtection(uintptr_t addr, DWORD& protectOut);
    bool SetProtection(uintptr_t addr, size_t size, DWORD newProtect, DWORD& oldProtect);

    static DWORD FindPidByName(const std::wstring& name);

private:
    HANDLE handle_ = nullptr;
};

} // namespace tracekit
