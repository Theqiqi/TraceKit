#include <gtest/gtest.h>
#include <iostream>
#include <iomanip>

#include "session/DebugSession.h"
#include "backend/Win32Runtime/Win32Runtime.h"
#include "accessor/PageAccessor.h"

using namespace tracekit;

/*
#include "component/PageComponent.h"

TEST(PageAccessorTest, QueryPageBasic)
{
    DWORD pid = 27964;   // 目标进程 PID
    uintptr_t addr = 0x00007FF72D900180;  // 要查询的地址

    DebugSession<Win32Runtime> session(pid);

    auto& page = session.Ctx().Page();

    PageComponent comp;
    comp.address = addr;

    bool ok = page.Query(comp);

    EXPECT_TRUE(ok) << "PageAccessor::Query failed";

    if (!ok) return;

    std::cout << "Page Info:\n";
    std::cout << "  BaseAddress: 0x" << std::hex << comp.baseAddress << "\n";
    std::cout << "  RegionSize : 0x" << std::hex << comp.regionSize << "\n";
    std::cout << "  Protect    : 0x" << std::hex << comp.protect << "\n";
    std::cout << "  State      : 0x" << std::hex << comp.state << "\n";
    std::cout << "  Type       : 0x" << std::hex << comp.type << "\n";
}

TEST(PageAccessorTest, QueryPageMultipleAddresses)
{
    DWORD pid = 27964;
    DebugSession<Win32Runtime> session(pid);

    auto& page = session.Ctx().Page();

    std::vector<uintptr_t> testAddrs = {
        0x00007FF72D900000,
        0x00007FF72D910000,
        0x00007FF72D920000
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

TEST(PageAccessorTest, QueryPageInvalidAddress)
{
    DWORD pid = 27964;
    DebugSession<Win32Runtime> session(pid);

    auto& page = session.Ctx().Page();

    PageComponent comp;
    comp.address = 0xFFFFFFFFFFFFFFFFULL; // 明显无效地址

    bool ok = page.Query(comp);

    EXPECT_FALSE(ok) << "Query should fail for invalid address";
}
*/