#include "Win32Runtime.h"
#include <Psapi.h>     // GetProcessMemoryInfo
#include <shellapi.h>  // ExtractIconExW, SHGetFileInfoW

#pragma comment(lib, "Psapi.lib")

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

        if (!handle_) {
            pid_ = 0;
            return false;
        }
        pid_ = pid;
        return true;
    }

    void Win32Runtime::Shutdown() {
        if (handle_) {
            CloseHandle(handle_);
            handle_ = nullptr;
        }
        pid_ = 0;
    }


    bool Win32Runtime::DoReadRaw(uintptr_t addr, void* buf, size_t size) {
        SIZE_T read = 0;
        return ReadProcessMemory(
            handle_,
            reinterpret_cast<LPCVOID>(addr),
            buf,
            size,
            &read
        ) != FALSE;
    }
    bool Win32Runtime::DoWriteRaw(uintptr_t addr, const void* buf, size_t size)
    {
        SIZE_T written = 0;
        return WriteProcessMemory(
            handle_,
            reinterpret_cast<LPVOID>(addr),
            buf,
            size,
            &written
        ) && written == size;
    }

    bool Win32Runtime::DoWriteSafe(uintptr_t addr, const void* buf, size_t size)
    {
        DWORD oldProtect = 0;
        DWORD currentProtect = 0;

        if (!QueryProtection(addr, currentProtect))
            return false;

        bool needRestore = false;

        if (!(currentProtect & PAGE_READWRITE) &&
            !(currentProtect & PAGE_WRITECOPY) &&
            !(currentProtect & PAGE_EXECUTE_READWRITE) &&
            !(currentProtect & PAGE_EXECUTE_WRITECOPY))
        {
            if (!SetProtection(addr, size, PAGE_EXECUTE_READWRITE, oldProtect))
                return false;

            needRestore = true;
        }

        bool ok = DoWriteRaw(addr, buf, size);

        if (needRestore) {
            DWORD tmp = 0;
            SetProtection(addr, size, oldProtect, tmp);
        }

        return ok;
    }





    bool Win32Runtime::QueryPage(uintptr_t addr, MEMORY_BASIC_INFORMATION& mbi) {
        return VirtualQueryEx(
            handle_,
            reinterpret_cast<LPCVOID>(addr),
            &mbi,
            sizeof(mbi)
        ) == sizeof(mbi);
    }
    bool Win32Runtime::QueryPage(PageComponent& comp)
    {
        MEMORY_BASIC_INFORMATION mbi{};
        if (!QueryPage(comp.address, mbi))
            return false;

        comp.baseAddress = (uintptr_t)mbi.BaseAddress;
        comp.regionSize = mbi.RegionSize;
        comp.protect = mbi.Protect;
        comp.state = mbi.State;
        comp.type = mbi.Type;

        return true;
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

    // ------------------------------------------------------------
    // 图标提取（平台相关，可在后台线程调用）
    // 返回原始 32-bit BGRA 像素数据，由 GUI 层负责转换为 QPixmap
    // ------------------------------------------------------------
    std::vector<uint8_t> Win32Runtime::GetProcessIconData(const std::wstring& exePath,
                                                            int& outWidth, int& outHeight)
    {
        outWidth = 0;
        outHeight = 0;

        HICON hIcon = nullptr;

        UINT count = ExtractIconExW(exePath.c_str(), 0, &hIcon, nullptr, 1);

        if (count == 0 || hIcon == nullptr) {
            // 回退：.exe 扩展名 → 系统默认程序图标（兼容 DPI 缩放，不会返回空）
            SHFILEINFOW sfi{};
            SHGetFileInfoW(L".exe", FILE_ATTRIBUTE_NORMAL, &sfi, sizeof(sfi),
                           SHGFI_ICON | SHGFI_SMALLICON | SHGFI_USEFILEATTRIBUTES);
            hIcon = sfi.hIcon;
        }

        if (!hIcon)
            return {};

        std::vector<uint8_t> pixels;

        ICONINFO ii{};
        if (GetIconInfo(hIcon, &ii)) {
            BITMAP bm{};
            if (ii.hbmColor && GetObjectW(ii.hbmColor, sizeof(bm), &bm)) {
                outWidth  = bm.bmWidth;
                outHeight = bm.bmHeight;

                BITMAPINFOHEADER bih{};
                bih.biSize        = sizeof(bih);
                bih.biWidth       = bm.bmWidth;
                bih.biHeight      = -bm.bmHeight;  // top-down
                bih.biPlanes      = 1;
                bih.biBitCount    = 32;
                bih.biCompression = BI_RGB;

                pixels.resize(outWidth * outHeight * 4);

                HDC hdc = GetDC(nullptr);
                GetDIBits(hdc, ii.hbmColor, 0, bm.bmHeight, pixels.data(),
                          reinterpret_cast<BITMAPINFO*>(&bih), DIB_RGB_COLORS);
                ReleaseDC(nullptr, hdc);
            }

            if (ii.hbmColor) DeleteObject(ii.hbmColor);
            if (ii.hbmMask)  DeleteObject(ii.hbmMask);
        }

        DestroyIcon(hIcon);
        return pixels;
    }

    // -------------------- process --------------------

    std::vector<PROCESSENTRY32W> Win32Runtime::EnumProcessesRaw() const {
        std::vector<PROCESSENTRY32W> list;

        HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
        if (snap == INVALID_HANDLE_VALUE)
            return list;

        PROCESSENTRY32W entry{};
        entry.dwSize = sizeof(entry);

        if (Process32FirstW(snap, &entry)) {
            do {
                list.push_back(entry);
            } while (Process32NextW(snap, &entry));
        }

        CloseHandle(snap);
        return list;
    }

    std::vector<ProcessBasicInfo> Win32Runtime::ListProcessesBasic() const {
        std::vector<ProcessBasicInfo> out;
        auto raw = EnumProcessesRaw();

        for (auto& e : raw) {
            ProcessBasicInfo info;
            info.pid = e.th32ProcessID;
            info.name = e.szExeFile;
            info.parentPid = e.th32ParentProcessID;
            info.threadCount = e.cntThreads;
            out.push_back(info);
        }
        return out;
    }


    DWORD Win32Runtime::FindPidByName(const std::wstring& name) {
        Win32Runtime rt;
        // 这里不需要 Initialize，因为只用快照 API
        auto raw = rt.EnumProcessesRaw();
        for (auto& e : raw) {
            if (_wcsicmp(e.szExeFile, name.c_str()) == 0)
                return e.th32ProcessID;
        }
        return 0;
    }

    // -------------------- module --------------------

    std::vector<MODULEENTRY32W> Win32Runtime::EnumModulesRaw() const {
        std::vector<MODULEENTRY32W> list;

        if (!pid_)
            return list;

        HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE, pid_);
        if (snap == INVALID_HANDLE_VALUE)
            return list;

        MODULEENTRY32W entry{};
        entry.dwSize = sizeof(entry);

        if (Module32FirstW(snap, &entry)) {
            do {
                list.push_back(entry);
            } while (Module32NextW(snap, &entry));
        }

        CloseHandle(snap);
        return list;
    }

    std::vector<ModuleInfo> Win32Runtime::ListModules() const {
        std::vector<ModuleInfo> list;
        auto raw = EnumModulesRaw();

        for (auto& entry : raw) {
            ModuleInfo info;
            info.base = reinterpret_cast<uintptr_t>(entry.modBaseAddr);
            info.size = entry.modBaseSize;
            info.name = entry.szModule;
            info.path = entry.szExePath;
            list.push_back(info);
        }

        return list;
    }

    uintptr_t Win32Runtime::GetModuleBase(const std::wstring& moduleName) const {
        auto modules = ListModules();
        for (auto& m : modules) {
            if (_wcsicmp(m.name.c_str(), moduleName.c_str()) == 0)
                return m.base;
        }
        return 0;
    }

    bool Win32Runtime::GetModuleInfo(const std::wstring& moduleName, ModuleInfo& out) const {
        auto modules = ListModules();
        for (auto& m : modules) {
            if (_wcsicmp(m.name.c_str(), moduleName.c_str()) == 0) {
                out = m;
                return true;
            }
        }
        return false;
    }

    // ------------------------------------------------------------
// 1) 基本信息（来自 Toolhelp32Snapshot）
// ------------------------------------------------------------
    bool Win32Runtime::GetProcessBasicInfo(DWORD pid, ProcessBasicInfo& out) const
    {
        auto list = EnumProcessesRaw();
        for (auto& e : list) {
            if (e.th32ProcessID == pid) {
                out.pid = pid;
                out.name = e.szExeFile;
                out.parentPid = e.th32ParentProcessID;
                out.threadCount = e.cntThreads;
                return true;
            }
        }
        return false;
    }

    // ------------------------------------------------------------
    // 2) 内存信息（WorkingSetSize）
    // ------------------------------------------------------------
    bool Win32Runtime::GetProcessMemory(DWORD pid, size_t& out) const
    {
        if (pid != pid_ || !handle_)
            return false;

        PROCESS_MEMORY_COUNTERS pmc{};
        if (!GetProcessMemoryInfo(handle_, &pmc, sizeof(pmc)))
            return false;

        out = pmc.WorkingSetSize;
        return true;
    }


    // ------------------------------------------------------------
    // 3) CPU 时间（kernel + user）
    // ------------------------------------------------------------
    bool Win32Runtime::GetProcessCpu(DWORD pid, double& out) const
    {
        if (pid != pid_ || !handle_)
            return false;

        FILETIME ftCreate{}, ftExit{}, ftKernel{}, ftUser{};
        if (!GetProcessTimes(handle_, &ftCreate, &ftExit, &ftKernel, &ftUser))
            return false;

        ULARGE_INTEGER k{}, u{};
        k.LowPart = ftKernel.dwLowDateTime;
        k.HighPart = ftKernel.dwHighDateTime;
        u.LowPart = ftUser.dwLowDateTime;
        u.HighPart = ftUser.dwHighDateTime;

        out = double(k.QuadPart + u.QuadPart) / 10000000.0; // 秒
        return true;
    }


    // ------------------------------------------------------------
    // 4) 优先级
    // ------------------------------------------------------------
    bool Win32Runtime::GetProcessPriority(DWORD pid, uint32_t& out) const
    {
        if (pid != pid_ || !handle_)
            return false;

        DWORD pri = GetPriorityClass(handle_);
        if (!pri)
            return false;

        out = pri;
        return true;
    }


    // ------------------------------------------------------------
    // 5) 完整路径
    // ------------------------------------------------------------
    bool Win32Runtime::GetProcessPath(DWORD pid, std::wstring& out) const
    {
        if (pid != pid_ || !handle_)
        {

            return false;
        }
     

        wchar_t buf[MAX_PATH];
        DWORD size = MAX_PATH;

        if (!QueryFullProcessImageNameW(handle_, 0, buf, &size))
        {
     
            return false;
        }

        out = buf;
        return true;
    }


} // namespace tracekit
