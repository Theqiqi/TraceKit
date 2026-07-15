#pragma once
#include <iostream>
#include <iomanip>
#include <cstdint>

#include "session/SessionTypes.h"
#include "component/PointerComponent.h"
#include "component/ModuleInfo.h"

namespace tracekit {

    inline void RunDemo()
    {
        constexpr const wchar_t* kProcessName = L"TestTarget.exe";

        // 从 target 输出抄来的
        constexpr uintptr_t kNode1RVA = 0x6038; // g_node1
        constexpr uintptr_t kOffsetNext = 0x10;   // offsetof(Node, next)

        // 查 PID
        DWORD pid = Win32Runtime::FindPidByName(kProcessName);
        if (!pid) {
            std::wcout << L"无法找到进程: " << kProcessName << L"\n";
            return;
        }

        Win32Session session(pid);

        // ✔ 修复：使用 Ctx().Module()
        auto& modules = session.Ctx().Module();
        ModuleInfo main = modules.GetMainModule();
        if (!main.base) {
            std::cout << "无法找到模块基址\n";
            return;
        }

        // g_node1 的地址
        uintptr_t addr = main.base + kNode1RVA;

        PointerComponent comp;
        comp.base = addr;
        comp.offsets = { kOffsetNext, kOffsetNext, kOffsetNext }; // 三级链
        comp.valid = false;

        auto& pointer = session.Pointer();

        if (!pointer.Resolve(comp)) {
            std::cout << "指针链解析失败\n";
            return;
        }

        std::cout << "指针链解析成功 → 0x"
            << std::hex << comp.result << std::dec << "\n";

        uint32_t value = 0;
        if (!pointer.Read(comp, value)) {
            std::cout << "读取失败\n";
            return;
        }

        std::cout << "读取成功: [0x"
            << std::hex << comp.result
            << "] = 0x" << value
            << std::dec << " (" << value << ")\n";
    }

} // namespace tracekit
