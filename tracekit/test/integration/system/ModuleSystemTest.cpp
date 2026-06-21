#include <gtest/gtest.h>
#include <windows.h>
#include <iostream>
#include <iomanip>

#include "session/SessionTypes.h"
#include "system/ModuleSystem.h"
#include "component/ModuleInfo.h"

using namespace tracekit;

namespace {
    constexpr const wchar_t* kTargetName = L"TestTarget.exe";
}

// ============================================================================
// ModuleSystem 测试（只验证 System 层的组合逻辑）
// ============================================================================

// -----------------------------
// 1) IsLoaded：便捷判断
// -----------------------------
TEST(ModuleSystemTest, IsLoadedConvenience)
{
    DWORD pid = Win32Runtime::FindPidByName(kTargetName);
    ASSERT_NE(pid, 0u) << kTargetName << L" 未运行，请先启动 test target";

    Win32Session session(pid);
    auto& modules = session.Module();

    EXPECT_TRUE(modules.IsLoaded(kTargetName));
    EXPECT_FALSE(modules.IsLoaded(L"definitely_not_loaded_xyz.dll"));
}

// -----------------------------
// 2) GetMainModule：主模块应有效
// -----------------------------
TEST(ModuleSystemTest, GetMainModuleValid)
{
    DWORD pid = Win32Runtime::FindPidByName(kTargetName);
    ASSERT_NE(pid, 0u);

    Win32Session session(pid);
    auto& modules = session.Module();

    ModuleInfo main = modules.GetMainModule();
    EXPECT_NE(main.base, 0u);
    EXPECT_GT(main.size, 0u);
    EXPECT_FALSE(main.name.empty());
    EXPECT_FALSE(main.path.empty());
}

// -----------------------------
// 3) ResolveAddress：把地址归类到所属模块，并给出 RVA
// -----------------------------
TEST(ModuleSystemTest, ResolveAddressInKnownModule)
{
    DWORD pid = Win32Runtime::FindPidByName(kTargetName);
    ASSERT_NE(pid, 0u);

    Win32Session session(pid);
    auto& modules = session.Module();

    ModuleInfo main = modules.GetMainModule();
    ASSERT_NE(main.base, 0u);

    constexpr uintptr_t kSomeRva = 0x190;
    uintptr_t probe = main.base + kSomeRva;

    ModuleInfo owner{};
    uintptr_t  rva = 0;

    ASSERT_TRUE(modules.ResolveAddress(probe, owner, rva));
    EXPECT_EQ(owner.base, main.base);
    EXPECT_EQ(rva, kSomeRva);

    std::wcout << L"ResolveAddress: 0x" << std::hex << probe
        << L" → module=" << owner.name
        << L" rva=0x" << rva << std::dec << L"\n";
}

// -----------------------------
// 4) ResolveAddress：无效地址应返回 false
// -----------------------------
TEST(ModuleSystemTest, ResolveAddressInvalid)
{
    DWORD pid = Win32Runtime::FindPidByName(kTargetName);
    ASSERT_NE(pid, 0u);

    Win32Session session(pid);
    auto& modules = session.Module();

    ModuleInfo owner{};
    uintptr_t  rva = 0;
    bool ok = modules.ResolveAddress(0x1ULL, owner, rva);
    EXPECT_FALSE(ok);
}
