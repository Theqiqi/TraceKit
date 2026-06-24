#include <gtest/gtest.h>
#include <windows.h>
#include <iostream>
#include <iomanip>

#include "session/SessionTypes.h"
#include "accessor/PageAccessor.h"
#include "component/PageComponent.h"
#include "component/ModuleInfo.h"

using namespace tracekit;

namespace {
    constexpr const wchar_t* kTargetName = L"TestTarget.exe";
    constexpr uintptr_t       kTargetOffset = 0x190;   // 相对模块基址的偏移
}

// ============================================================================
// PageAccessor 测试
// ============================================================================

// -----------------------------
// 查询单个地址的页面信息
// -----------------------------
TEST(PageAccessorTest, QueryPageBasic)
{
    DWORD pid = Win32Runtime::FindPidByName(kTargetName);
    ASSERT_NE(pid, 0u) << kTargetName << L" 未运行，请先启动 test target";

    Win32Session session(pid);

    // ✔ 修复：使用 Ctx().Module()
    auto& modules = session.Ctx().Module();
    ModuleInfo main = modules.GetMainModule();
    uintptr_t addr = main.base + kTargetOffset;

    auto& page = session.Ctx().Page();

    PageComponent comp;
    comp.address = addr;

    bool ok = page.Query(comp);

    EXPECT_TRUE(ok);
    if (!ok) return;

    std::cout << "Page Info:\n";
    std::cout << "  BaseAddress: 0x" << std::hex << comp.baseAddress << "\n";
    std::cout << "  RegionSize : 0x" << std::hex << comp.regionSize << "\n";
    std::cout << "  Protect    : 0x" << std::hex << comp.protect << "\n";
    std::cout << "  State      : 0x" << std::hex << comp.state << "\n";
    std::cout << "  Type       : 0x" << std::hex << comp.type << "\n";
}

// -----------------------------
// 查询多个地址的页面信息
// -----------------------------
TEST(PageAccessorTest, QueryPageMultipleAddresses)
{
    DWORD pid = Win32Runtime::FindPidByName(kTargetName);
    ASSERT_NE(pid, 0u);

    Win32Session session(pid);

    // ✔ 修复
    auto& modules = session.Ctx().Module();
    ModuleInfo main = modules.GetMainModule();
    uintptr_t base = main.base + kTargetOffset;

    auto& page = session.Ctx().Page();

    std::vector<uintptr_t> testAddrs = {
        base,
        base + 0x1000,
        base + 0x2000
    };

    for (auto addr : testAddrs)
    {
        PageComponent comp;
        comp.address = addr;

        bool ok = page.Query(comp);

        EXPECT_TRUE(ok) << "PageAccessor::Query failed at address 0x"
            << std::hex << addr;

        if (ok) {
            std::cout << "Address 0x" << std::hex << addr
                << " → Base 0x" << comp.baseAddress
                << " Size 0x" << comp.regionSize
                << " Protect 0x" << comp.protect << "\n";
        }
    }
}

// -----------------------------
// 查询无效地址
// -----------------------------
TEST(PageAccessorTest, QueryPageInvalidAddress)
{
    DWORD pid = Win32Runtime::FindPidByName(kTargetName);
    ASSERT_NE(pid, 0u);

    Win32Session session(pid);

    auto& page = session.Ctx().Page();

    PageComponent comp;
    comp.address = 0xFFFFFFFFFFFFFFFFULL; // 明显无效地址

    bool ok = page.Query(comp);

    EXPECT_FALSE(ok);
}
