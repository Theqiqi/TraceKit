#include <gtest/gtest.h>
#include <iostream>
#include <iomanip>

#include "session/SessionTypes.h"
#include "system/PointerSystem.h"
#include "component/PointerComponent.h"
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
// PointerSystem 测试
// ============================================================================

// -----------------------------
// Resolve + Read<uint32_t>
// -----------------------------
TEST(PointerSystemTest, ResolveAndReadU32)
{
    ASSERT_TRUE(ResolveTarget());

    Win32Session session(g_pid);
    auto& pointer = session.Pointer();

    PointerComponent comp;
    comp.base = g_addr;
    comp.offsets = { 0x10 };
    comp.valid = false;

    bool ok = pointer.Resolve(comp);

    EXPECT_TRUE(ok);
    EXPECT_TRUE(comp.valid);

    if (!ok) return;

    std::cout << "Pointer resolved to: 0x"
        << std::hex << comp.result << std::dec << "\n";

    uint32_t value = 0;
    bool readOk = pointer.Read(comp, value);

    EXPECT_TRUE(readOk);

    if (readOk) {
        std::cout << "PointerSystem.Read: 0x"
            << std::hex << comp.result
            << " = 0x" << value
            << std::dec << " (" << value << ")\n";
    }
}

// -----------------------------
// 无效指针链
// -----------------------------
TEST(PointerSystemTest, ResolveInvalidPointer)
{
    ASSERT_TRUE(ResolveTarget());

    Win32Session session(g_pid);
    auto& pointer = session.Pointer();

    PointerComponent comp;
    comp.base = 0xFFFFFFFFFFFFFFFFULL; // 明显无效
    comp.offsets = { 0x10 };

    bool ok = pointer.Resolve(comp);

    EXPECT_FALSE(ok);
    EXPECT_FALSE(comp.valid);
}

// -----------------------------
// Read 自动触发 Resolve
// -----------------------------
TEST(PointerSystemTest, ReadWithoutResolveShouldAutoResolve)
{
    ASSERT_TRUE(ResolveTarget());

    Win32Session session(g_pid);
    auto& pointer = session.Pointer();

    PointerComponent comp;
    comp.base = g_addr;
    comp.offsets = { 0x10 };
    comp.valid = false;  // 故意不调用 Resolve()

    uint32_t value = 0;
    bool ok = pointer.Read(comp, value);

    EXPECT_TRUE(ok);
    EXPECT_TRUE(comp.valid);
}
