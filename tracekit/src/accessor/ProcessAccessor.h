#pragma once
#include <string>
#include <vector>

#include "component/ProcessInfo.h"

namespace tracekit {

    template<class Runtime>
    class ProcessAccessor {
    public:
        explicit ProcessAccessor(Runtime& rt)
            : runtime_(rt)
        {
        }

        // 根据进程名查 PID（Runtime::FindPidByName 是静态函数）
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
            out.memory = runtime_.GetProcessMemory(out.pid, mem) ? mem : 0;

            // CPU
            double cpu = 0.0;
            out.cpu = runtime_.GetProcessCpu(out.pid, cpu) ? cpu : 0.0;

            // 优先级
            uint32_t pri = 0;
            out.priority = runtime_.GetProcessPriority(out.pid, pri) ? pri : 0;

            // 路径
            std::wstring path;
            if (runtime_.GetProcessPath(out.pid, path))
                out.path = std::move(path);
            else
                out.path.clear();

            // 图标不在 Accessor 层处理
            // out.iconData / iconWidth / iconHeight 由上层 System / ViewModel 决定是否填充

            return true;
        }

    private:
        Runtime& runtime_;
    };

} // namespace tracekit
