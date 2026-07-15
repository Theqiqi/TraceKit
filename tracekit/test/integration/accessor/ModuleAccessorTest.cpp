#include <gtest/gtest.h>
#include <windows.h>

#include "session/SessionTypes.h"
#include "component/ModuleInfo.h"

using namespace tracekit;

namespace {
    constexpr const wchar_t* kTargetProcessName = L"TestTarget.exe";
}

// ------------------------------------------------------------
// 1) 测试 IsLoaded
// ------------------------------------------------------------
TEST(ModuleAccessorTest, IsLoaded)
{
    DWORD pid = Win32Runtime::FindPidByName(kTargetProcessName);
    ASSERT_NE(pid, 0u) << kTargetProcessName << L" 未运行，请先启动 test target";

    Win32Session session(pid);
    auto& mod = session.Ctx().Module();

    ModuleInfo main = mod.GetMainModule();
    ASSERT_FALSE(main.name.empty());

    EXPECT_TRUE(mod.IsLoaded(main.name));
    EXPECT_FALSE(mod.IsLoaded(L"definitely_not_loaded_xyz.dll"));
}

// ------------------------------------------------------------
// 2) 测试 ListModules
// ------------------------------------------------------------
TEST(ModuleAccessorTest, ListModules)
{
    DWORD pid = Win32Runtime::FindPidByName(kTargetProcessName);
    ASSERT_NE(pid, 0u);

    Win32Session session(pid);
    auto& mod = session.Ctx().Module();

    auto modules = mod.ListModules();
    EXPECT_FALSE(modules.empty());

    bool found = false;
    for (auto& m : modules) {
        if (_wcsicmp(m.name.c_str(), kTargetProcessName) == 0) {
            found = true;
            EXPECT_NE(m.base, 0u);
            EXPECT_GT(m.size, 0u);
            EXPECT_FALSE(m.path.empty());
        }
    }

    EXPECT_TRUE(found) << "未找到模块 " << kTargetProcessName;
}

// ------------------------------------------------------------
// 3) 测试 GetModuleBase
// ------------------------------------------------------------
TEST(ModuleAccessorTest, GetModuleBase)
{
    DWORD pid = Win32Runtime::FindPidByName(kTargetProcessName);
    ASSERT_NE(pid, 0u);

    Win32Session session(pid);
    auto& mod = session.Ctx().Module();

    uintptr_t base = mod.GetModuleBase(kTargetProcessName);
    EXPECT_NE(base, 0u);
}

// ------------------------------------------------------------
// 4) 测试 GetModuleInfo
// ------------------------------------------------------------
TEST(ModuleAccessorTest, GetModuleInfo)
{
    DWORD pid = Win32Runtime::FindPidByName(kTargetProcessName);
    ASSERT_NE(pid, 0u);

    Win32Session session(pid);
    auto& mod = session.Ctx().Module();

    ModuleInfo info;
    bool ok = mod.GetModuleInfo(kTargetProcessName, info);

    EXPECT_TRUE(ok);
    if (!ok) return;

    EXPECT_NE(info.base, 0u);
    EXPECT_GT(info.size, 0u);
    EXPECT_FALSE(info.name.empty());
    EXPECT_FALSE(info.path.empty());
}

// ------------------------------------------------------------
// 5) 测试 ResolveAddress
// ------------------------------------------------------------
TEST(ModuleAccessorTest, ResolveAddress)
{
    DWORD pid = Win32Runtime::FindPidByName(kTargetProcessName);
    ASSERT_NE(pid, 0u);

    Win32Session session(pid);
    auto& mod = session.Ctx().Module();

    ModuleInfo main = mod.GetMainModule();
    ASSERT_NE(main.base, 0u);

    uintptr_t probe = main.base + 0x100;

    ModuleInfo owner{};
    uintptr_t rva = 0;

    ASSERT_TRUE(mod.ResolveAddress(probe, owner, rva));
    EXPECT_EQ(owner.base, main.base);
    EXPECT_EQ(rva, 0x100);
}
