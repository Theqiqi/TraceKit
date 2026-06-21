#pragma once
#include <string>
#include <vector>
#include <iostream> 

#include "component/ProcessInfo.h"


namespace tracekit {
    inline void PrintProcessInfo(const ProcessInfo& info) {
        std::wcout << L"[PID=" << info.pid
            << L"] Name=" << info.name
            << L" PPID=" << info.parentPid
            << L" Threads=" << info.threadCount
            << L" Mem=" << info.memory
            << L" CPU=" << info.cpu
            << L" Pri=" << info.priority
            << L" Path=" << info.path
            << std::endl;
    }
    template<class Runtime>
    class ProcessAccessor {
    public:
        explicit ProcessAccessor(Runtime& rt)
            : runtime_(rt)
        {
        }

        // 根据进程名查 PID（Win32Runtime::FindPidByName 是静态函数//
        std::uint32_t FindPidByName(const std::wstring& name) {
            return Runtime::FindPidByName(name);
        }

        // 列出所有进程（轻量：pid + name）
        std::vector<ProcessBasicInfo> ListProcessesBasic() {
            return runtime_.ListProcessesBasic();
        }

        // 查询单个进程的完整信息（组合 Runtime 的原子接口）
        bool Query(ProcessInfo& out) {
            if (out.pid == 0)
                return false;

            ProcessBasicInfo basic{};
            basic.pid = out.pid;

            // 基本信息：name / parentPid / threadCount
            if (!runtime_.GetProcessBasicInfo(out.pid, basic))
                return false;

            out.name = basic.name;
            out.parentPid = basic.parentPid;
            out.threadCount = basic.threadCount;

            // 内存
            size_t mem = 0;
            if (runtime_.GetProcessMemory(out.pid, mem))
                out.memory = mem;
            else
                out.memory = 0;

            // CPU
            double cpu = 0.0;
            if (runtime_.GetProcessCpu(out.pid, cpu))
                out.cpu = cpu;
            else
                out.cpu = 0.0;

            // 优先级
            uint32_t pri = 0;
            if (runtime_.GetProcessPriority(out.pid, pri))
                out.priority = pri;
            else
                out.priority = 0;

            // 路径
            std::wstring path;
            if (runtime_.GetProcessPath(out.pid, path))
                out.path = std::move(path);
            else
                out.path.clear();

            return true;
        }

    private:
        Runtime& runtime_;
    };

} // namespace tracekit
