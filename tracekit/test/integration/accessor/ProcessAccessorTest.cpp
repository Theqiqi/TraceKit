#include <gtest/gtest.h>
#include <windows.h>

#include "session/SessionTypes.h"
#include "component/ProcessInfo.h"

using namespace tracekit;

namespace {
    constexpr const wchar_t* kTargetProcessName = L"TestTarget.exe";
}

// ------------------------------------------------------------
// 1) 测试 FindPidByName
// ------------------------------------------------------------
TEST(ProcessAccessorTest, FindPidByName)
{
    DWORD pid = Win32Runtime::FindPidByName(kTargetProcessName);
    EXPECT_NE(pid, 0u) << kTargetProcessName << " 未运行，请先启动 test target";
}

// ------------------------------------------------------------
// 2) 测试 ListProcessesBasic
// ------------------------------------------------------------
TEST(ProcessAccessorTest, ListProcessesBasic)
{
    Win32Runtime rt;
    auto list = rt.ListProcessesBasic();

    EXPECT_FALSE(list.empty());

    bool found = false;
    for (auto& p : list) {
        if (_wcsicmp(p.name.c_str(), kTargetProcessName) == 0) {
            found = true;
            EXPECT_GT(p.pid, 0u);
        }
    }

    EXPECT_TRUE(found) << "ListProcessesBasic 未找到 " << kTargetProcessName;
}

// ------------------------------------------------------------
// 3) 测试 Query（组合原子 API）
// ------------------------------------------------------------
TEST(ProcessAccessorTest, QueryFullInfo)
{
    DWORD pid = Win32Runtime::FindPidByName(kTargetProcessName);
    ASSERT_NE(pid, 0u) << kTargetProcessName << " 未运行，请先启动 test target";

    Win32Session session(pid);
    auto& proc = session.Ctx().Process();

    ProcessInfo info;
    info.pid = pid;

    bool ok = proc.Query(info);
    ASSERT_TRUE(ok) << "ProcessAccessor::Query 失败";

    // 基本字段
    EXPECT_EQ(info.pid, pid);
    EXPECT_FALSE(info.name.empty());
    EXPECT_GT(info.threadCount, 0u);
    EXPECT_GE(info.parentPid, 0u);

    // 内存
    EXPECT_GT(info.memory, 0u);

    // CPU
    EXPECT_GE(info.cpu, 0.0);

    // 优先级
    EXPECT_GT(info.priority, 0u);

    // 路径
    EXPECT_FALSE(info.path.empty());
    EXPECT_NE(info.path.find(L"TestTarget"), std::wstring::npos);
}
