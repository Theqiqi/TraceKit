#include <gtest/gtest.h>
#include <iostream>
#include <iomanip>

#include "session/SessionTypes.h"
#include "accessor/ProcessAccessor.h"

using namespace tracekit;

/*
#include "component/ProcessComponent.h"
#include "component/ModuleComponent.h"
#include "component/ThreadComponent.h"

TEST(ProcessAccessorTest, QueryBasicInfo)
{
    DWORD pid = 27964;   // 目标进程 PID
    Win32Session session(pid);

    auto& proc = session.Ctx().Process();

    ProcessComponent comp;
    comp.pid = pid;

    bool ok = proc.Query(comp);

    EXPECT_TRUE(ok) << "ProcessAccessor::Query failed";

    if (!ok) return;

    std::cout << "Process Info:\n";
    std::cout << "  PID        : " << comp.pid << "\n";
    std::cout << "  Parent PID : " << comp.parentPid << "\n";
    std::cout << "  Threads    : " << comp.threadCount << "\n";
    std::cout << "  Priority   : " << comp.priority << "\n";
}
*/
/*
TEST(ProcessAccessorTest, EnumModules)
{
    DWORD pid = 27964;
    Win32Session session(pid);

    auto& proc = session.Ctx().Process();

    std::vector<ModuleComponent> modules;
    bool ok = proc.EnumModules(modules);

    EXPECT_TRUE(ok) << "ProcessAccessor::EnumModules failed";
    EXPECT_FALSE(modules.empty()) << "Module list should not be empty";

    if (!ok) return;

    std::cout << "Modules (" << modules.size() << "):\n";
    for (auto& m : modules)
    {
        std::cout << "  Base: 0x" << std::hex << m.baseAddress
            << " Size: 0x" << m.size
            << " Name: " << m.name << "\n";
    }
}

TEST(ProcessAccessorTest, EnumThreads)
{
    DWORD pid = 27964;
    Win32Session session(pid);

    auto& proc = session.Ctx().Process();

    std::vector<ThreadComponent> threads;
    bool ok = proc.EnumThreads(threads);

    EXPECT_TRUE(ok) << "ProcessAccessor::EnumThreads failed";
    EXPECT_FALSE(threads.empty()) << "Thread list should not be empty";

    if (!ok) return;

    std::cout << "Threads (" << threads.size() << "):\n";
    for (auto& t : threads)
    {
        std::cout << "  TID: " << std::dec << t.tid
            << " Priority: " << t.priority << "\n";
    }
}

TEST(ProcessAccessorTest, EnumModulesInvalidPID)
{
    DWORD pid = 99999999; // 明显无效 PID
    Win32Session session(pid);

    auto& proc = session.Ctx().Process();

    std::vector<ModuleComponent> modules;
    bool ok = proc.EnumModules(modules);

    EXPECT_FALSE(ok);
    EXPECT_TRUE(modules.empty());
}

TEST(ProcessAccessorTest, EnumThreadsInvalidPID)
{
    DWORD pid = 99999999;
    Win32Session session(pid);

    auto& proc = session.Ctx().Process();

    std::vector<ThreadComponent> threads;
    bool ok = proc.EnumThreads(threads);

    EXPECT_FALSE(ok);
    EXPECT_TRUE(threads.empty());
}
*/