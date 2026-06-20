#include <gtest/gtest.h>
#include <iostream>
#include <iomanip>

#include "session/SessionTypes.h"
#include "component/ProcessInfo.h"
#include "component/ModuleInfo.h"

using namespace tracekit;

namespace {
    constexpr const wchar_t* kTargetName = L"TestTarget.exe";
    constexpr uintptr_t kTargetOffset = 0x190; // 相对模块基址的偏移

    DWORD     g_pid = 0;
    uintptr_t g_addr = 0;

    bool ResolveTarget()
    {
        if (g_pid != 0 && g_addr != 0)
            return true;

        // 1) 通过 Process 接口找到 PID
        DWORD pid = Win32Runtime::FindPidByName(kTargetName);
        if (!pid)
            return false;

        g_pid = pid;

        // 2) 通过 Module 接口找到模块基址
        Win32Session session(pid);
        auto& mod = session.Ctx().Module();

        uintptr_t base = mod.GetModuleBase(kTargetName);
        if (!base)
            return false;

        // 3) 计算最终地址：模块基址 + 偏移
        g_addr = base + kTargetOffset;
        return true;
    }
}

// ------------------------------------------------------------
// Read<uint32_t>
// ------------------------------------------------------------
TEST(MemoryAccessorTest, ReadU32)
{
    ASSERT_TRUE(ResolveTarget()) << "无法解析目标进程和地址，请确认 TestTarget.exe 已运行";

    Win32Session session(g_pid);
    auto& mem = session.Ctx().Memory();

    uint32_t value = 0;
    bool ok = mem.Read(g_addr, value);

    EXPECT_TRUE(ok) << "MemoryAccessor::Read<uint32_t> failed";

    if (ok) {
        std::cout << "ReadU32: [0x"
            << std::hex << g_addr
            << "] = 0x" << value
            << std::dec << " (" << value << ")\n";
    }
}

// ------------------------------------------------------------
// ReadRaw (256 bytes)
// ------------------------------------------------------------
TEST(MemoryAccessorTest, ReadBytes256)
{
    ASSERT_TRUE(ResolveTarget()) << "无法解析目标进程和地址，请确认 TestTarget.exe 已运行";

    Win32Session session(g_pid);
    auto& mem = session.Ctx().Memory();

    std::vector<uint8_t> buffer(256);

    bool ok = mem.ReadRaw(g_addr, buffer.data(), buffer.size());
    EXPECT_TRUE(ok) << "MemoryAccessor::ReadRaw failed";

    if (ok) {
        std::cout << "ReadBytes256: first 16 bytes = ";
        for (int i = 0; i < 16; i++) {
            std::cout << std::hex << std::setw(2) << std::setfill('0')
                << static_cast<int>(buffer[i]) << " ";
        }
        std::cout << "\n";
    }
}

// ------------------------------------------------------------
// Write<uint32_t> + Verify
// ------------------------------------------------------------
TEST(MemoryAccessorTest, WriteAndVerifyU32)
{
    ASSERT_TRUE(ResolveTarget()) << "无法解析目标进程和地址，请确认 TestTarget.exe 已运行";

    Win32Session session(g_pid);
    auto& mem = session.Ctx().Memory();

    uint32_t original = 0;
    ASSERT_TRUE(mem.Read(g_addr, original)) << "Failed to read original value";

    uint32_t testValue = 0x12345678;
    bool writeOk = mem.Write(g_addr, testValue);
    EXPECT_TRUE(writeOk) << "MemoryAccessor::Write failed";

    uint32_t verify = 0;
    bool readBackOk = mem.Read(g_addr, verify);

    EXPECT_TRUE(readBackOk);
    EXPECT_EQ(verify, testValue);

    // 恢复原值（避免破坏目标进程）
    mem.Write(g_addr, original);
}

// ------------------------------------------------------------
// Read<float>
// ------------------------------------------------------------
TEST(MemoryAccessorTest, ReadFloat)
{
    ASSERT_TRUE(ResolveTarget()) << "无法解析目标进程和地址，请确认 TestTarget.exe 已运行";

    Win32Session session(g_pid);
    auto& mem = session.Ctx().Memory();

    float value = 0.0f;
    bool ok = mem.Read(g_addr, value);

    EXPECT_TRUE(ok) << "MemoryAccessor::Read<float> failed";

    if (ok) {
        std::cout << "Read<float>: " << value << "\n";
    }
}

// ------------------------------------------------------------
// Read<double>
// ------------------------------------------------------------
TEST(MemoryAccessorTest, ReadDouble)
{
    ASSERT_TRUE(ResolveTarget()) << "无法解析目标进程和地址，请确认 TestTarget.exe 已运行";

    Win32Session session(g_pid);
    auto& mem = session.Ctx().Memory();

    double value = 0.0;
    bool ok = mem.Read(g_addr, value);

    EXPECT_TRUE(ok) << "MemoryAccessor::Read<double> failed";

    if (ok) {
        std::cout << "Read<double>: " << value << "\n";
    }
}

// ------------------------------------------------------------
// Read<int64_t>
// ------------------------------------------------------------
TEST(MemoryAccessorTest, ReadInt64)
{
    ASSERT_TRUE(ResolveTarget()) << "无法解析目标进程和地址，请确认 TestTarget.exe 已运行";

    Win32Session session(g_pid);
    auto& mem = session.Ctx().Memory();

    int64_t value = 0;
    bool ok = mem.Read(g_addr, value);

    EXPECT_TRUE(ok) << "MemoryAccessor::Read<int64_t> failed";

    if (ok) {
        std::cout << "Read<int64>: " << value << "\n";
    }
}
