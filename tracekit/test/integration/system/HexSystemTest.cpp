#include <gtest/gtest.h>
#include <windows.h>
#include <iostream>
#include <iomanip>

#include "session/SessionTypes.h"
#include "system/HexSystem.h"
#include "component/HexComponent.h"
#include "component/ModuleInfo.h"

using namespace tracekit;

namespace {
    constexpr const wchar_t* kTargetName = L"TestTarget.exe";
    constexpr uintptr_t       kTargetOffset = 0x190;   // 相对模块基址的偏移
}

// ============================================================================
// HexSystem 测试
// ============================================================================

TEST(HexSystemTest, Read256Bytes)
{
    DWORD pid = Win32Runtime::FindPidByName(kTargetName);
    ASSERT_NE(pid, 0u) << kTargetName << L" 未运行，请先启动 test target";

    Win32Session session(pid);
    auto& modules = session.Ctx().Module();
    ModuleInfo main = modules.GetMainModule();
    uintptr_t addr = main.base + kTargetOffset;

    auto& hex = session.Hex();

    HexComponent comp;
    comp.address = addr;
    comp.count = 256;

    bool ok = hex.Read(comp);
    EXPECT_TRUE(ok);
    if (!ok) return;

    EXPECT_EQ(comp.bytes.size(), 256);

    auto lines = hex.GetLines(comp);
    EXPECT_FALSE(lines.empty());

    uintptr_t lineAddr = comp.address;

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
    DWORD pid = Win32Runtime::FindPidByName(kTargetName);
    ASSERT_NE(pid, 0u);

    Win32Session session(pid);
    auto& hex = session.Hex();

    HexComponent comp;
    comp.address = 0xFFFFFFFFFFFFFFFFULL; // 明显无效地址
    comp.count = 64;

    bool ok = hex.Read(comp);

    EXPECT_FALSE(ok);
    EXPECT_TRUE(comp.bytes.empty());
}
