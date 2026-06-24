#include <gtest/gtest.h>
#include <windows.h>
#include <iostream>
#include <iomanip>

#include "session/SessionTypes.h"
#include "system/PointerSystem.h"
#include "component/PointerComponent.h"
#include "component/ModuleInfo.h"

using namespace tracekit;

namespace {
    constexpr const wchar_t* kTargetName = L"TestTarget.exe";
    constexpr uintptr_t       kRootOffset = 0xe050; // g_root 的 RVA
}

// ============================================================================
// PointerSystem 测试
// ============================================================================

// -----------------------------
// Resolve + Read<uint32_t>
// -----------------------------
TEST(PointerSystemTest, ResolveAndReadU32)
{
    DWORD pid = Win32Runtime::FindPidByName(kTargetName);
    ASSERT_NE(pid, 0u) << kTargetName << L" 未运行，请先启动 test target";

    Win32Session session(pid);
    auto& modules = session.Ctx().Module();
    ModuleInfo main = modules.GetMainModule();
    uintptr_t addr = main.base + kRootOffset;

    auto& pointer = session.Pointer();

    PointerComponent comp;
    comp.base = addr;                     // &g_root
    comp.offsets = { 0x0, 0x10, 0x10, 0x10 }; // root → n1 → n2 → n3 → value
    comp.valid = false;

    bool ok = pointer.Resolve(comp);

    EXPECT_TRUE(ok);
    EXPECT_TRUE(comp.valid);

    uint32_t value = 0;
    bool readOk = pointer.Read(comp, value);

    EXPECT_TRUE(readOk);
}

// -----------------------------
// 无效指针链
// -----------------------------
TEST(PointerSystemTest, ResolveInvalidPointer)
{
    DWORD pid = Win32Runtime::FindPidByName(kTargetName);
    ASSERT_NE(pid, 0u);

    Win32Session session(pid);
    auto& pointer = session.Pointer();

    PointerComponent comp;
    comp.base = 0xFFFFFFFFFFFFFFFFULL; // 明显无效
    comp.offsets = { 0x10, 0x10, 0x10 };

    bool ok = pointer.Resolve(comp);

    EXPECT_FALSE(ok);
    EXPECT_FALSE(comp.valid);
}

// -----------------------------
// Read 自动触发 Resolve
// -----------------------------
TEST(PointerSystemTest, ReadWithoutResolveShouldAutoResolve)
{
    DWORD pid = Win32Runtime::FindPidByName(kTargetName);
    ASSERT_NE(pid, 0u);

    Win32Session session(pid);
    auto& modules = session.Ctx().Module();
    ModuleInfo main = modules.GetMainModule();
    uintptr_t addr = main.base + kRootOffset;

    auto& pointer = session.Pointer();

    PointerComponent comp;
    comp.base = addr;                     // &g_root
    comp.offsets = { 0x0, 0x10, 0x10, 0x10 }; // 完整链
    comp.valid = false;                    // 故意不调用 Resolve()

    uint32_t value = 0;
    bool ok = pointer.Read(comp, value);

    EXPECT_TRUE(ok);
    EXPECT_TRUE(comp.valid);
}
