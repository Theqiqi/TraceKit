#include <gtest/gtest.h>
#include <iostream>
#include <iomanip>

#include "session/DebugSession.h"
#include "backend/Win32Runtime/Win32Runtime.h"
#include "system/HexSystem.h"
#include "component/HexComponent.h"

using namespace tracekit;

namespace {
    DWORD pid = 24852;   // 目标进程 PID
    uintptr_t gt_addr = 0x00007FF72D900190;// 要读取的地址
}


TEST(HexSystemTest, Read256Bytes)
{
 
    uintptr_t addr = gt_addr;

    DebugSession<Win32Runtime> session(pid);
    auto& hex = session.Hex();

    // -----------------------------
    // 构造 HexComponent
    // -----------------------------
    HexComponent comp;
    comp.address = addr;
    comp.count = 256;

    // -----------------------------
    // 调用 HexSystem 读取内存
    // -----------------------------
    bool ok = hex.Read(comp);

    EXPECT_TRUE(ok) << "HexSystem.Read() failed";
    if (!ok) return;

    EXPECT_EQ(comp.bytes.size(), 256);

    // -----------------------------
    // 分行（16 字节一行）
    // -----------------------------
    auto lines = hex.GetLines(comp);
    EXPECT_FALSE(lines.empty());

    uintptr_t lineAddr = comp.address;

    // -----------------------------
    // 打印每一行（可选）
    // -----------------------------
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
 
    DebugSession<Win32Runtime> session(pid);

    auto& hex = session.Hex();

    HexComponent comp;
    comp.address = 0xFFFFFFFFFFFFFFFFULL; // 明显无效地址
    comp.count = 64;

    bool ok = hex.Read(comp);

    EXPECT_FALSE(ok);
    EXPECT_TRUE(comp.bytes.empty());
}
