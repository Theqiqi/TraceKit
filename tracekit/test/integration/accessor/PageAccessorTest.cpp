#include <gtest/gtest.h>
#include <iostream>
#include <iomanip>

#include "session/SessionTypes.h"
#include "accessor/PageAccessor.h"
#include "component/PageComponent.h"
#include "component/ModuleInfo.h"

using namespace tracekit;

namespace {
    constexpr const wchar_t* kTargetName = L"TestTarget.exe";
    constexpr uintptr_t kTargetOffset = 0x190;   // 相对模块基址的偏移

    DWORD     g_pid = 0;
    uintptr_t g_addr = 0;

    bool ResolveTarget()
    {
        if (g_pid != 0 && g_addr != 0)
            return true;

        // 1) 查 PID
        DWORD pid = Win32Runtime::FindPidByName(kTargetName);
        if (!pid)
            return false;

        g_pid = pid;

        // 2) 查模块基址
        Win32Session session(pid);
        auto& mod = session.Ctx().Module();

        uintptr_t base = mod.GetModuleBase(kTargetName);
        if (!base)
            return false;

        // 3) 计算最终地址
        g_addr = base + kTargetOffset;
        return true;
    }
}

// ============================================================================
// PageAccessor 测试
// ============================================================================

// -----------------------------
// 查询单个地址的页面信息
// -----------------------------
TEST(PageAccessorTest, QueryPageBasic)
{
    ASSERT_TRUE(ResolveTarget());

    Win32Session session(g_pid);
    auto& page = session.Ctx().Page();

    PageComponent comp;
    comp.address = g_addr;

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
    ASSERT_TRUE(ResolveTarget());

    Win32Session session(g_pid);
    auto& page = session.Ctx().Page();

    std::vector<uintptr_t> testAddrs = {
        g_addr,
        g_addr + 0x1000,
        g_addr + 0x2000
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
    ASSERT_TRUE(ResolveTarget());

    Win32Session session(g_pid);
    auto& page = session.Ctx().Page();

    PageComponent comp;
    comp.address = 0xFFFFFFFFFFFFFFFFULL; // 明显无效地址

    bool ok = page.Query(comp);

    EXPECT_FALSE(ok);
}
