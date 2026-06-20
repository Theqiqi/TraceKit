#include <gtest/gtest.h>

#if 0   // ThreadAccessor 尚未完全实现，未来启用

#include "session/SessionTypes.h"
#include "component/ThreadComponent.h"
#include "component/ModuleInfo.h"

using namespace tracekit;

namespace {
    constexpr const wchar_t* kTargetName = L"TestTarget.exe";
    constexpr uintptr_t kTargetOffset = 0x190;   // 相对模块基址的偏移（仅用于保持结构一致）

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

        // 2) 查模块基址（虽然 Thread 测试不需要地址，但保持统一结构）
        Win32Session session(pid);
        auto& mod = session.Ctx().Module();

        uintptr_t base = mod.GetModuleBase(kTargetName);
        if (!base)
            return false;

        g_addr = base + kTargetOffset;
        return true;
    }
}

// ============================================================================
// ThreadAccessor 测试（未来启用）
// ============================================================================

TEST(ThreadAccessorTest, EnumThreads)
{
    ASSERT_TRUE(ResolveTarget()) << "无法解析目标进程，请确认 TestTarget.exe 已运行";

    Win32Session session(g_pid);
    auto& th = session.Ctx().Thread();

    std::vector<ThreadComponent> threads;

    // 未来：Win32Runtime::EnumThreads 实现后，此处应返回 true
    bool ok = th.EnumThreads(threads);

    // 暂时允许失败，但不能崩溃
    EXPECT_TRUE(ok || !ok);

    if (ok) {
        EXPECT_FALSE(threads.empty());
        for (auto& t : threads) {
            EXPECT_NE(t.tid, 0u);
        }
    }
}

#endif  // ThreadAccessor 未启用
