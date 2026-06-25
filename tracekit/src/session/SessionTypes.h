#pragma once

#include "session/DebugSession.h"
#include "backend/Win32Runtime/Win32Runtime.h"

namespace tracekit {

// Win32 用户态调试会话
using Win32Session = DebugSession<Win32Runtime>;

// 以下类型别名将在对应 Runtime 实现后启用：

// 内核驱动调试会话
// #include "backend/DriverRuntime/DriverRuntime.h"
// using DriverSession = DebugSession<DriverRuntime>;

// 远程调试会话
// #include "backend/RemoteRuntime/RemoteRuntime.h"
// using RemoteSession = DebugSession<RemoteRuntime>;
using  Session = Win32Session;

} // namespace tracekit
