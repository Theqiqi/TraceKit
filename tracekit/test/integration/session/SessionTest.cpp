#include <gtest/gtest.h>
#include <windows.h>
#include <iostream>
#include <iomanip>

#include "session/SessionTypes.h"
#include "system/PointerSystem.h"
#include "component/PointerComponent.h"
#include "system/HexSystem.h"
#include "component/HexComponent.h"
#include "component/ProcessInfo.h"
#include "component/ModuleInfo.h"

using namespace tracekit;

namespace {
    constexpr const wchar_t* kTargetName = L"TestTarget.exe";
    constexpr uintptr_t       kValueOffset = 0x6000; // g_value 的 RVA
}

// ============================================================================
// 多会话测试（同一 Runtime — Win32Runtime）
// ============================================================================

// -----------------------------
// 两个 Session 独立读取同一进程
// -----------------------------
TEST(DebugSessionMultiTest, TwoSessionsSameProcess)
{
    DWORD pid = Win32Runtime::FindPidByName(kTargetName);
    ASSERT_NE(pid, 0u);

    Win32Session session(pid);
    auto& modules = session.Ctx().Module();
    ModuleInfo main = modules.GetMainModule();
    uintptr_t addr = main.base + kValueOffset;

    Win32Session session1(pid);
    Win32Session session2(pid);

    auto& mem1 = session1.Ctx().Memory();
    auto& mem2 = session2.Ctx().Memory();

    uint32_t v1 = 0, v2 = 0;
    bool ok1 = mem1.Read(addr, v1);
    bool ok2 = mem2.Read(addr, v2);

    EXPECT_TRUE(ok1);
    EXPECT_TRUE(ok2);
    if (ok1 && ok2) EXPECT_EQ(v1, v2);
}

// -----------------------------
// 两个 Session 互相不影响对方的读写
// -----------------------------
TEST(DebugSessionMultiTest, TwoSessionsIndependentReadWrite)
{
    DWORD pid = Win32Runtime::FindPidByName(kTargetName);
    ASSERT_NE(pid, 0u);

    Win32Session session(pid);
    auto& modules = session.Ctx().Module();
    ModuleInfo main = modules.GetMainModule();
    uintptr_t addr = main.base + kValueOffset;

    Win32Session session1(pid);
    Win32Session session2(pid);

    auto& mem1 = session1.Ctx().Memory();
    auto& mem2 = session2.Ctx().Memory();

    uint32_t original = 0;
    ASSERT_TRUE(mem1.Read(addr, original));

    uint32_t testVal1 = 0xAAAAAAAA;
    EXPECT_TRUE(mem1.Write(addr, testVal1));

    uint32_t readByS2 = 0;
    EXPECT_TRUE(mem2.Read(addr, readByS2));
    EXPECT_EQ(readByS2, testVal1);

    // 恢复原值
    mem1.Write(addr, original);
}

// -----------------------------
// 两个 Session 使用不同子系统（Memory / Hex）
// -----------------------------
TEST(DebugSessionMultiTest, TwoSessionsDifferentSubsystems)
{
    DWORD pid = Win32Runtime::FindPidByName(kTargetName);
    ASSERT_NE(pid, 0u);

    Win32Session session(pid);
    auto& modules = session.Ctx().Module();
    ModuleInfo main = modules.GetMainModule();
    uintptr_t addr = main.base + kValueOffset;

    Win32Session session1(pid);
    Win32Session session2(pid);

    auto& mem = session1.Ctx().Memory();
    uint32_t value = 0;
    EXPECT_TRUE(mem.Read(addr, value));

    auto& hex = session2.Hex();
    HexComponent comp;
    comp.address = addr;
    comp.count = 64;

    EXPECT_TRUE(hex.Read(comp));
    EXPECT_EQ(comp.bytes.size(), 64);
}

// -----------------------------
// 两个 Session 同时使用 Pointer 系统
// -----------------------------
TEST(DebugSessionMultiTest, TwoSessionsWithPointerSystem)
{
    DWORD pid = Win32Runtime::FindPidByName(kTargetName);
    ASSERT_NE(pid, 0u);

    Win32Session session(pid);
    auto& modules = session.Ctx().Module();
    ModuleInfo main = modules.GetMainModule();
    uintptr_t addr = main.base + kValueOffset;

    Win32Session session1(pid);
    Win32Session session2(pid);

    auto& ptr1 = session1.Pointer();
    auto& ptr2 = session2.Pointer();

    PointerComponent comp1;
    comp1.base = addr;

    PointerComponent comp2;
    comp2.base = addr;

    uint32_t v1 = 0, v2 = 0;
    bool ok1 = ptr1.Read(comp1, v1);
    bool ok2 = ptr2.Read(comp2, v2);

    EXPECT_TRUE(ok1);
    EXPECT_TRUE(ok2);
    if (ok1 && ok2) EXPECT_EQ(v1, v2);
}


// ============================================================================
// 多 Runtime 测试（DriverRuntime 尚未实现，暂时注释掉）
// 取消注释以下代码后，需要实现 backend/DriverRuntime/DriverRuntime.h
// ============================================================================
#if 0

// 假设的 DriverRuntime 头文件（内核驱动后端）
// #include "backend/DriverRuntime/DriverRuntime.h"

TEST(DebugSessionMultiRuntime, Win32AndDriverCoexist)
{
    ASSERT_TRUE(ResolveTarget());

    // Win32 用户态 Session
    Win32Session win32Session(g_pid);
    auto& win32Mem = win32Session.Ctx().Memory();

    uint32_t win32Val = 0;
    bool win32Ok = win32Mem.Read(g_addr, win32Val);
    EXPECT_TRUE(win32Ok);

    // 驱动 Session（未来启用）
    // DebugSession<DriverRuntime> driverSession(g_pid);
    // auto& driverMem = driverSession.Ctx().Memory();
    // uint32_t driverVal = 0;
    // bool driverOk = driverMem.Read(g_addr, driverVal);
    // EXPECT_TRUE(driverOk);

    // if (win32Ok && driverOk)
    //     EXPECT_EQ(win32Val, driverVal);
}

TEST(DebugSessionMultiRuntime, DifferentRuntimeHexSystem)
{
    ASSERT_TRUE(ResolveTarget());

    Win32Session win32Session(g_pid);
    auto& win32Hex = win32Session.Hex();

    HexComponent win32Comp;
    win32Comp.address = g_addr;
    win32Comp.count = 64;

    bool win32Ok = win32Hex.Read(win32Comp);
    EXPECT_TRUE(win32Ok);
    EXPECT_EQ(win32Comp.bytes.size(), 64);

    // DebugSession<DriverRuntime> driverSession(g_pid);
    // auto& driverHex = driverSession.Hex();

    // HexComponent driverComp;
    // driverComp.address = g_addr;
    // driverComp.count = 64;

    // bool driverOk = driverHex.Read(driverComp);
    // EXPECT_TRUE(driverOk);
    // EXPECT_EQ(driverComp.bytes.size(), 64);
}

TEST(DebugSessionMultiRuntime, ThreeRuntimesCoexist)
{
    ASSERT_TRUE(ResolveTarget());

    Win32Session win32(g_pid);
    auto& wm = win32.Ctx().Memory();

    uint32_t v1 = 0;
    EXPECT_TRUE(wm.Read(g_addr, v1));

    // DebugSession<DriverRuntime> driver(g_pid);
    // auto& dm = driver.Ctx().Memory();
    // uint32_t v2 = 0;
    // EXPECT_TRUE(dm.Read(g_addr, v2));
    // EXPECT_EQ(v1, v2);

    // DebugSession<RemoteRuntime> remote("192.168.1.100", 1337);
    // auto& rm = remote.Ctx().Memory();
    // uint32_t v3 = 0;
    // EXPECT_TRUE(rm.Read(g_addr, v3));
    // EXPECT_EQ(v1, v3);
}

TEST(DebugSessionMultiRuntime, MultiRuntimeMultiProcess)
{
    ASSERT_TRUE(ResolveTarget());

    // 未来：pidA / pidB 可以通过 FindPidByName 查不同进程
    DWORD pidA = g_pid;
    DWORD pidB = g_pid; // 未来可替换为另一个进程

    Win32Session s1(pidA);
    auto& m1 = s1.Ctx().Memory();

    uint32_t val = 0;
    EXPECT_TRUE(m1.Read(g_addr, val));

    // DebugSession<DriverRuntime> s2(pidA);
    // auto& m2 = s2.Ctx().Memory();
    // uint32_t val2 = 0;
    // EXPECT_TRUE(m2.Read(g_addr, val2));
    // EXPECT_EQ(val, val2);

    // Win32Session s3(pidB);
    // DebugSession<DriverRuntime> s4(pidB);
}

#endif // 0
