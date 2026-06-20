#include <gtest/gtest.h>
#include <iostream>
#include <iomanip>

#include "session/DebugSession.h"
#include "backend/Win32Runtime/Win32Runtime.h"
#include "system/PointerSystem.h"
#include "component/PointerComponent.h"

using namespace tracekit;

DWORD pid = 27964;   // 目标进程 PID
uintptr_t gt_addr = 0x00007FF72D900190;

TEST(PointerSystemTest, ResolveAndReadU32)
{

    DebugSession<Win32Runtime> session(pid);

    auto& pointer = session.Pointer();

    // -----------------------------
    // 构造一个指针链
    // base -> [offset1]
    // -----------------------------
    PointerComponent comp;
    comp.base = gt_addr;   // 你要测试的基址
    comp.offsets = { 0x10 };          // 示例偏移链
    comp.valid = false;

    // -----------------------------
    // 解析指针链
    // -----------------------------
    bool ok = pointer.Resolve(comp);

    EXPECT_TRUE(ok) << "PointerSystem.Resolve() failed";
    EXPECT_TRUE(comp.valid) << "PointerComponent should be valid after Resolve()";

    if (!ok) return;

    std::cout << "Pointer resolved to: 0x"
        << std::hex << comp.result << std::dec << "\n";

    // -----------------------------
    // 读取指针最终地址的 4 字节
    // -----------------------------
    uint32_t value = 0;
    bool readOk = pointer.Read(comp, value);

    EXPECT_TRUE(readOk) << "PointerSystem.Read() failed";

    if (readOk) {
        std::cout << "PointerSystem.Read: 0x"
            << std::hex << comp.result
            << " = 0x" << value
            << std::dec << " (" << value << ")\n";
    }
}

TEST(PointerSystemTest, ResolveInvalidPointer)
{
    DebugSession<Win32Runtime> session(pid);

    auto& pointer = session.Pointer();

    PointerComponent comp;
    comp.base = 0xFFFFFFFFFFFFFFFFULL; // 明显无效地址
    comp.offsets = { 0x10 };

    bool ok = pointer.Resolve(comp);

    EXPECT_FALSE(ok);
    EXPECT_FALSE(comp.valid);
}

TEST(PointerSystemTest, ReadWithoutResolveShouldAutoResolve)
{
    DebugSession<Win32Runtime> session(pid);

    auto& pointer = session.Pointer();

    PointerComponent comp;
    comp.base = gt_addr;
    comp.offsets = { 0x10 };
    comp.valid = false;  // 故意不调用 Resolve()

    uint32_t value = 0;
    bool ok = pointer.Read(comp, value);

    EXPECT_TRUE(ok) << "PointerSystem.Read() should auto-resolve pointer chain";
    EXPECT_TRUE(comp.valid);
}
