#include "Win32Runtime.h"

namespace tracekit {

Win32Runtime::Win32Runtime() {}

Win32Runtime::~Win32Runtime() {
    Shutdown();
}

bool Win32Runtime::Initialize(DWORD pid) {
    Shutdown();
    handle_ = OpenProcess(
        PROCESS_VM_READ |
        PROCESS_VM_WRITE |
        PROCESS_VM_OPERATION |
        PROCESS_QUERY_INFORMATION,
        FALSE,
        pid
    );
    return handle_ != nullptr;
}

void Win32Runtime::Shutdown() {
    if (handle_) {
        CloseHandle(handle_);
        handle_ = nullptr;
    }
}

HANDLE Win32Runtime::Handle() const {
    return handle_;
}

bool Win32Runtime::DoRead(uintptr_t addr, void* buf, size_t size) {
    SIZE_T read = 0;
    return ReadProcessMemory(
        handle_,
        reinterpret_cast<LPCVOID>(addr),
        buf,
        size,
        &read
    ) != FALSE;
}

bool Win32Runtime::DoWrite(uintptr_t addr, const void* buf, size_t size) {
    SIZE_T written = 0;
    return WriteProcessMemory(
        handle_,
        reinterpret_cast<LPVOID>(addr),
        buf,
        size,
        &written
    ) != FALSE;
}

bool Win32Runtime::QueryPage(uintptr_t addr, MEMORY_BASIC_INFORMATION& mbi) {
    return VirtualQueryEx(
        handle_,
        reinterpret_cast<LPCVOID>(addr),
        &mbi,
        sizeof(mbi)
    ) == sizeof(mbi);
}

bool Win32Runtime::QueryProtection(uintptr_t addr, DWORD& protectOut) {
    MEMORY_BASIC_INFORMATION mbi{};
    if (!QueryPage(addr, mbi))
        return false;
    protectOut = mbi.Protect;
    return true;
}

bool Win32Runtime::SetProtection(uintptr_t addr, size_t size, DWORD newProtect, DWORD& oldProtect) {
    return VirtualProtectEx(
        handle_,
        reinterpret_cast<LPVOID>(addr),
        size,
        newProtect,
        &oldProtect
    ) != FALSE;
}

DWORD Win32Runtime::FindPidByName(const std::wstring& name) {
    PROCESSENTRY32W entry{};
    entry.dwSize = sizeof(entry);

    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snap == INVALID_HANDLE_VALUE)
        return 0;

    if (Process32FirstW(snap, &entry)) {
        do {
            if (_wcsicmp(entry.szExeFile, name.c_str()) == 0) {
                CloseHandle(snap);
                return entry.th32ProcessID;
            }
        } while (Process32NextW(snap, &entry));
    }

    CloseHandle(snap);
    return 0;
}

} // namespace tracekit
