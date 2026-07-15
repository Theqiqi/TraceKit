#include <gtest/gtest.h>
#include <windows.h>
#include <iostream>
#include <iomanip>

#include "session/SessionTypes.h"
#include "component/ProcessInfo.h"
#include "component/ModuleInfo.h"

using namespace tracekit;

namespace {
    constexpr const wchar_t* kTargetName = L"TestTarget.exe";
    constexpr uintptr_t       kTargetOffset = 0x190; // 相对模块基址的偏移
}

// ------------------------------------------------------------
// Read<uint32_t>
// ------------------------------------------------------------
TEST(MemoryAccessorTest, ReadU32)
{
    DWORD pid = Win32Runtime::FindPidByName(kTargetName);
    ASSERT_NE(pid, 0u) << kTargetName << L" 未运行，请先启动 test target";

    Win32Session session(pid);
    auto& modules = session.Ctx().Module();   // ✔ 修复

    ModuleInfo main = modules.GetMainModule();
    uintptr_t addr = main.base + kTargetOffset;

    auto& mem = session.Ctx().Memory();

    uint32_t value = 0;
    bool ok = mem.Read(addr, value);

    EXPECT_TRUE(ok) << "MemoryAccessor::Read<uint32_t> failed";

    if (ok) {
        std::cout << "ReadU32: [0x"
            << std::hex << addr
            << "] = 0x" << value
            << std::dec << " (" << value << ")\n";
    }
}

// ------------------------------------------------------------
// ReadRaw (256 bytes)
// ------------------------------------------------------------
TEST(MemoryAccessorTest, ReadBytes256)
{
    DWORD pid = Win32Runtime::FindPidByName(kTargetName);
    ASSERT_NE(pid, 0u);

    Win32Session session(pid);
    auto& modules = session.Ctx().Module();   // ✔ 修复

    ModuleInfo main = modules.GetMainModule();
    uintptr_t addr = main.base + kTargetOffset;

    auto& mem = session.Ctx().Memory();

    std::vector<uint8_t> buffer(256);

    bool ok = mem.ReadRaw(addr, buffer.data(), buffer.size());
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
    DWORD pid = Win32Runtime::FindPidByName(kTargetName);
    ASSERT_NE(pid, 0u);

    Win32Session session(pid);
    auto& modules = session.Ctx().Module();   // ✔ 修复

    ModuleInfo main = modules.GetMainModule();
    uintptr_t addr = main.base + kTargetOffset;

    auto& mem = session.Ctx().Memory();

    uint32_t original = 0;
    ASSERT_TRUE(mem.Read(addr, original)) << "Failed to read original value";

    uint32_t testValue = 0x12345678;
    bool writeOk = mem.Write(addr, testValue);
    EXPECT_TRUE(writeOk) << "MemoryAccessor::Write failed";

    uint32_t verify = 0;
    bool readBackOk = mem.Read(addr, verify);

    EXPECT_TRUE(readBackOk);
    EXPECT_EQ(verify, testValue);

    // 恢复原值（避免破坏目标进程）
    mem.Write(addr, original);
}

// ------------------------------------------------------------
// Read<float>
// ------------------------------------------------------------
TEST(MemoryAccessorTest, ReadFloat)
{
    DWORD pid = Win32Runtime::FindPidByName(kTargetName);
    ASSERT_NE(pid, 0u);

    Win32Session session(pid);
    auto& modules = session.Ctx().Module();   // ✔ 修复

    ModuleInfo main = modules.GetMainModule();
    uintptr_t addr = main.base + kTargetOffset;

    auto& mem = session.Ctx().Memory();

    float value = 0.0f;
    bool ok = mem.Read(addr, value);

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
    DWORD pid = Win32Runtime::FindPidByName(kTargetName);
    ASSERT_NE(pid, 0u);

    Win32Session session(pid);
    auto& modules = session.Ctx().Module();   // ✔ 修复

    ModuleInfo main = modules.GetMainModule();
    uintptr_t addr = main.base + kTargetOffset;

    auto& mem = session.Ctx().Memory();

    double value = 0.0;
    bool ok = mem.Read(addr, value);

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
    DWORD pid = Win32Runtime::FindPidByName(kTargetName);
    ASSERT_NE(pid, 0u);

    Win32Session session(pid);
    auto& modules = session.Ctx().Module();   // ✔ 修复

    ModuleInfo main = modules.GetMainModule();
    uintptr_t addr = main.base + kTargetOffset;

    auto& mem = session.Ctx().Memory();

    int64_t value = 0;
    bool ok = mem.Read(addr, value);

    EXPECT_TRUE(ok) << "MemoryAccessor::Read<int64_t> failed";

    if (ok) {
        std::cout << "Read<int64>: " << value << "\n";
    }
}
