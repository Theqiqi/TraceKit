#include <gtest/gtest.h>
#include <iostream>
#include <iomanip>

#include "session/DebugSession.h"
#include "backend/Win32Runtime/Win32Runtime.h"

using namespace tracekit;

namespace {
    DWORD pid = 24852;   // 目标进程 PID
    uintptr_t gt_addr = 0x00007FF72D900190;// 要读取的地址
}

TEST(MemoryAccessorTest, ReadU32)
{

    uintptr_t addr = gt_addr;  

    DebugSession<Win32Runtime> session(pid);

    auto& mem = session.Ctx().Memory();

    uint32_t value = 0;
    bool ok = mem.Read(addr, value);

    EXPECT_TRUE(ok) << "MemoryAccessor::Read failed";

    if (ok) {
        std::cout << "ReadU32: [0x"
            << std::hex << addr
            << "] = 0x" << value
            << std::dec << " (" << value << ")\n";
    }
}

TEST(MemoryAccessorTest, ReadBytes256)
{

    uintptr_t addr = gt_addr;

    DebugSession<Win32Runtime> session(pid);

    auto& mem = session.Ctx().Memory();

    std::vector<uint8_t> buffer(256);

    bool ok = mem.ReadRaw(addr, buffer.data(), buffer.size());

    EXPECT_TRUE(ok) << "MemoryAccessor::Read(bytes) failed";

    if (ok) {
        std::cout << "ReadBytes256: first 16 bytes = ";
        for (int i = 0; i < 16; i++) {
            std::cout << std::hex << std::setw(2) << std::setfill('0')
                << (int)buffer[i] << " ";
        }
        std::cout << "\n";
    }
}

TEST(MemoryAccessorTest, WriteAndVerifyU32)
{

    uintptr_t addr = gt_addr;

    DebugSession<Win32Runtime> session(pid);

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
TEST(MemoryAccessorTest, ReadFloat)
{
    uintptr_t addr = gt_addr;    // 这个地址必须是 float

    DebugSession<Win32Runtime> session(pid);
    auto& mem = session.Ctx().Memory();

    float value = 0.0f;
    bool ok = mem.Read(addr, value);

    EXPECT_TRUE(ok) << "MemoryAccessor::Read<float> failed";

    if (ok) {
        std::cout << "Read<float>: " << value << "\n";
    }
}

TEST(MemoryAccessorTest, ReadDouble)
{

    uintptr_t addr = gt_addr;   // double 地址

    DebugSession<Win32Runtime> session(pid);
    auto& mem = session.Ctx().Memory();

    double value = 0.0;
    bool ok = mem.Read(addr, value);

    EXPECT_TRUE(ok) << "MemoryAccessor::Read<double> failed";

    if (ok) {
        std::cout << "Read<double>: " << value << "\n";
    }
}

TEST(MemoryAccessorTest, ReadInt64)
{
    uintptr_t addr = gt_addr;

    DebugSession<Win32Runtime> session(pid);
    auto& mem = session.Ctx().Memory();

    int64_t value = 0;
    bool ok = mem.Read(addr, value);

    EXPECT_TRUE(ok) << "MemoryAccessor::Read<int64_t> failed";

    if (ok) {
        std::cout << "Read<int64>: " << value << "\n";
    }
}
