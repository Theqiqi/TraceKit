#include <gtest/gtest.h>
#include <iostream>
#include <iomanip>

#include "session/SessionTypes.h"
#include "system/HexSystem.h"
#include "component/HexComponent.h"
#include "component/ModuleInfo.h"

using namespace tracekit;

namespace {
    constexpr const wchar_t* kTargetName = L"TestTarget.exe";
    constexpr uintptr_t kTargetOffset = 0x190;   // 相对模块基址的偏移

    DWORD     g_pid = 0;
    uintptr_t g_addr = 0;

    bool ResolveTarget()
    {
        if (g_pid != 0 && g_addr != 0)
            return true;

        // 1) 查 PID
        DWORD pid = Win32Runtime::FindPidByName(kTargetName);
        if (!pid)
            return false;

        g_pid = pid;

        // 2) 查模块基址
        Win32Session session(pid);
        auto& mod = session.Ctx().Module();

        uintptr_t base = mod.GetModuleBase(kTargetName);
        if (!base)
            return false;

        // 3) 计算最终地址
        g_addr = base + kTargetOffset;
        return true;
    }
}

// ============================================================================
// HexSystem 测试
// ============================================================================

TEST(HexSystemTest, Read256Bytes)
{
    ASSERT_TRUE(ResolveTarget()) << "无法解析目标进程，请确认 TestTarget.exe 已运行";

    Win32Session session(g_pid);
    auto& hex = session.Hex();

    HexComponent comp;
    comp.address = g_addr;
    comp.count = 256;

    bool ok = hex.Read(comp);
    EXPECT_TRUE(ok);
    if (!ok) return;

    EXPECT_EQ(comp.bytes.size(), 256);

    auto lines = hex.GetLines(comp);
    EXPECT_FALSE(lines.empty());

    uintptr_t lineAddr = comp.address;

    for (auto& line : lines) {
        std::string hexStr = hex.GetHexString(line);
        std::string asciiStr = hex.GetAsciiString(line);

        std::cout << std::hex << lineAddr << "  "
            << hexStr << " | "
            << asciiStr << "\n";

        lineAddr += line.size();
    }
}

TEST(HexSystemTest, ReadInvalidAddress)
{
    ASSERT_TRUE(ResolveTarget());

    Win32Session session(g_pid);
    auto& hex = session.Hex();

    HexComponent comp;
    comp.address = 0xFFFFFFFFFFFFFFFFULL; // 明显无效地址
    comp.count = 64;

    bool ok = hex.Read(comp);

    EXPECT_FALSE(ok);
    EXPECT_TRUE(comp.bytes.empty());
}
