#include <gtest/gtest.h>

#include "session/DebugSession.h"
#include "backend/Win32Runtime/Win32Runtime.h"
#include "system/PointerSystem.h"
#include "component/PointerComponent.h"
#include "system/HexSystem.h"
#include "component/HexComponent.h"

using namespace tracekit;

namespace {
    DWORD pid = 24852;                          // 目标进程 PID
    uintptr_t gt_addr = 0x00007FF72D900190;     // 测试地址
}

// ============================================================================
// 多会话测试（同一 Runtime — Win32Runtime）
// ============================================================================

// -----------------------------
// 两个 Session 独立读取同一进程
// -----------------------------
TEST(DebugSessionMultiTest, TwoSessionsSameProcess) {
    DebugSession<Win32Runtime> session1(pid);
    DebugSession<Win32Runtime> session2(pid);

    auto& mem1 = session1.Ctx().Memory();
    auto& mem2 = session2.Ctx().Memory();

    uint32_t v1 = 0, v2 = 0;
    bool ok1 = mem1.Read(gt_addr, v1);
    bool ok2 = mem2.Read(gt_addr, v2);

    EXPECT_TRUE(ok1) << "Session1 read failed";
    EXPECT_TRUE(ok2) << "Session2 read failed";

    // 同一地址应读到相同值
    if (ok1 && ok2) {
        EXPECT_EQ(v1, v2)
            << "Two sessions should read the same value from the same address";
    }
}

// -----------------------------
// 两个 Session 互相不影响对方的读写
// -----------------------------
// 注意：此测试会修改目标进程内存并立即恢复。
//       若测试中途崩溃，可能残留写入值。仅用于开发环境。
TEST(DebugSessionMultiTest, TwoSessionsIndependentReadWrite) {
    DebugSession<Win32Runtime> session1(pid);
    DebugSession<Win32Runtime> session2(pid);

    auto& mem1 = session1.Ctx().Memory();
    auto& mem2 = session2.Ctx().Memory();

    // 保存原始值
    uint32_t original = 0;
    ASSERT_TRUE(mem1.Read(gt_addr, original));

    uint32_t testVal1 = 0xAAAAAAAA;
    uint32_t testVal2 = 0xBBBBBBBB;

    // session1 写入
    bool w1 = mem1.Write(gt_addr, testVal1);
    EXPECT_TRUE(w1);

    // session2 读回来 — 应该看到 session1 的写入（同一进程）
    uint32_t readByS2 = 0;
    bool r2 = mem2.Read(gt_addr, readByS2);
    EXPECT_TRUE(r2);
    if (r2) {
        EXPECT_EQ(readByS2, testVal1);
    }

    // 恢复原值
    mem1.Write(gt_addr, original);
}

// -----------------------------
// 两个 Session 交替使用不同子系统（Memory / Hex）
// -----------------------------
TEST(DebugSessionMultiTest, TwoSessionsDifferentSubsystems) {
    DebugSession<Win32Runtime> session1(pid);
    DebugSession<Win32Runtime> session2(pid);

    // session1 → MemoryAccessor
    auto& mem = session1.Ctx().Memory();
    uint32_t value = 0;
    bool okMem = mem.Read(gt_addr, value);
    EXPECT_TRUE(okMem);

    // session2 → HexSystem
    auto& hex = session2.Hex();
    HexComponent comp;
    comp.address = gt_addr;
    comp.count = 64;
    bool okHex = hex.Read(comp);
    EXPECT_TRUE(okHex);
    if (okHex) {
        EXPECT_EQ(comp.bytes.size(), 64);
    }

    // 两个 Session 完全独立
    EXPECT_TRUE(okMem && okHex)
        << "Two sessions should work independently with different subsystems";
}

// -----------------------------
// 两个 Session 同时使用 Pointer 系统
// -----------------------------
TEST(DebugSessionMultiTest, TwoSessionsWithPointerSystem) {
    DebugSession<Win32Runtime> session1(pid);
    DebugSession<Win32Runtime> session2(pid);

    auto& ptr1 = session1.Pointer();
    auto& ptr2 = session2.Pointer();

    PointerComponent comp1;
    comp1.base = gt_addr;
    comp1.offsets = {};
    comp1.valid = false;

    PointerComponent comp2;
    comp2.base = gt_addr;
    comp2.offsets = {};
    comp2.valid = false;

    uint32_t v1 = 0, v2 = 0;
    bool ok1 = ptr1.Read(comp1, v1);
    bool ok2 = ptr2.Read(comp2, v2);

    EXPECT_TRUE(ok1) << "Session1 Pointer::Read failed";
    EXPECT_TRUE(ok2) << "Session2 Pointer::Read failed";

    if (ok1 && ok2) {
        EXPECT_EQ(v1, v2)
            << "Two sessions should resolve the same pointer to the same value";
    }
}

// ============================================================================
// 多 Runtime 测试（DriverRuntime 尚未实现，暂时注释掉）
// 取消注释以下代码后，需要实现 backend/DriverRuntime/DriverRuntime.h
// ============================================================================
#if 0

// 假设的 DriverRuntime 头文件（内核驱动后端）
// #include "backend/DriverRuntime/DriverRuntime.h"

// -----------------------------
// Win32 + Driver 两个 Session 共存
// -----------------------------
TEST(DebugSessionMultiRuntime, Win32AndDriverCoexist) {
    DWORD pid = 1234;

    // Win32 用户态 Session
    DebugSession<Win32Runtime> win32Session(pid);
    auto& win32Mem = win32Session.Ctx().Memory();
    uint32_t win32Val = 0;
    bool win32Ok = win32Mem.Read(gt_addr, win32Val);
    EXPECT_TRUE(win32Ok);

    // 驱动 Session — 当 DriverRuntime 实现后取消注释
    // DebugSession<DriverRuntime> driverSession(pid);
    // auto& driverMem = driverSession.Ctx().Memory();
    // uint32_t driverVal = 0;
    // bool driverOk = driverMem.Read(gt_addr, driverVal);
    // EXPECT_TRUE(driverOk);

    // 两个 Session 互不干扰，可以读取同一个进程但通过不同后端
    // if (win32Ok && driverOk) {
    //     EXPECT_EQ(win32Val, driverVal)
    //         << "Win32 and Driver backends should see the same memory";
    // }
}

// -----------------------------
// 两个不同 Runtime 的 Session 使用 Hex System
// -----------------------------
TEST(DebugSessionMultiRuntime, DifferentRuntimeHexSystem) {
    DWORD pid = 1234;

    DebugSession<Win32Runtime> win32Session(pid);
    auto& win32Hex = win32Session.Hex();

    // DebugSession<DriverRuntime> driverSession(pid);
    // auto& driverHex = driverSession.Hex();

    HexComponent win32Comp;
    win32Comp.address = gt_addr;
    win32Comp.count = 64;
    bool win32Ok = win32Hex.Read(win32Comp);
    EXPECT_TRUE(win32Ok);
    EXPECT_EQ(win32Comp.bytes.size(), 64);

    // HexComponent driverComp;
    // driverComp.address = gt_addr;
    // driverComp.count = 64;
    // bool driverOk = driverHex.Read(driverComp);
    // EXPECT_TRUE(driverOk);
    // EXPECT_EQ(driverComp.bytes.size(), 64);
}

// -----------------------------
// 三个不同 Runtime 的 Session 同时存在
// -----------------------------
TEST(DebugSessionMultiRuntime, ThreeRuntimesCoexist) {
    DWORD pid = 1234;

    // 未来可能有 Win32 / Driver / Remote 三种 Runtime
    DebugSession<Win32Runtime> win32(pid);
    // DebugSession<DriverRuntime> driver(pid);
    // DebugSession<RemoteRuntime> remote("192.168.1.100", 1337);

    auto& wm = win32.Ctx().Memory();
    // auto& dm = driver.Ctx().Memory();
    // auto& rm = remote.Ctx().Memory();

    uint32_t v1 = 0;
    bool ok = wm.Read(gt_addr, v1);
    EXPECT_TRUE(ok);

    // uint32_t v2 = 0;
    // EXPECT_TRUE(dm.Read(gt_addr, v2));
    // EXPECT_EQ(v1, v2);

    // uint32_t v3 = 0;
    // EXPECT_TRUE(rm.Read(gt_addr, v3));
    // EXPECT_EQ(v1, v3);
}

// -----------------------------
// 多 Runtime 多 PID 混合场景
// -----------------------------
TEST(DebugSessionMultiRuntime, MultiRuntimeMultiProcess) {
    DWORD pidA = 1000;
    DWORD pidB = 2000;

    DebugSession<Win32Runtime> s1(pidA);
    // DebugSession<DriverRuntime> s2(pidA);   // 同一进程，不同后端
    // DebugSession<Win32Runtime> s3(pidB);     // 不同进程，Win32
    // DebugSession<DriverRuntime> s4(pidB);    // 不同进程，驱动

    // 所有 Session 互相独立 — 至少 Win32 session 应正常工作
    auto& m1 = s1.Ctx().Memory();
    uint32_t val = 0;
    EXPECT_TRUE(m1.Read(gt_addr, val))
        << "Win32 session should read memory in multi-runtime scenario";

    // 当 DriverRuntime 实现后，取消注释以下断言：
    // auto& m2 = s2.Ctx().Memory();
    // uint32_t val2 = 0;
    // EXPECT_TRUE(m2.Read(gt_addr, val2));
    // EXPECT_EQ(val, val2);
}

#endif // 0 — 多 Runtime 测试（待 DriverRuntime 实现后启用）
