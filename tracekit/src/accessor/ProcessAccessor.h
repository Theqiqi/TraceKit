#pragma once
#include <windows.h>
#include <string>
#include <cstdint>

namespace tracekit {

template<class Runtime>
class ProcessAccessor {
public:
    explicit ProcessAccessor(Runtime& rt)
        : runtime_(rt)
    {
    }

    // 进程名 → PID
    DWORD FindPidByName(const std::wstring& name) {
        return runtime_.FindPidByName(name);
    }

    // 你以后可以在这里加更多进程相关能力：
    // - EnumProcesses()
    // - GetProcessPath()
    // - GetParentPid()
    // 等等

private:
    Runtime& runtime_;
};

} // namespace tracekit
