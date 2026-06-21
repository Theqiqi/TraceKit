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

    // 传入 offset，返回 pid 和地址
    bool ResolveTarget(uintptr_t offset, DWORD& pidOut, uintptr_t& addrOut)
    {
        DWORD pid = Win32Runtime::FindPidByName(kTargetName);
        if (!pid) return false;

        Win32Session session(pid);
        auto& mod = session.Ctx().Module();

        uintptr_t base = mod.GetModuleBase(kTargetName);
        if (!base) return false;

        pidOut = pid;
        addrOut = base + offset;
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
    DWORD pid;
    uintptr_t addr;

    // g_root 的 RVA = 0xE050
    ASSERT_TRUE(ResolveTarget(0xE050, pid, addr));

    Win32Session session(pid);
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
    DWORD pid;
    uintptr_t addr;

    // 仍然需要一个有效 pid
    ASSERT_TRUE(ResolveTarget(0xE050, pid, addr));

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
    DWORD pid;
    uintptr_t addr;

    ASSERT_TRUE(ResolveTarget(0xE050, pid, addr)); // g_root

    Win32Session session(pid);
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
