# TraceKit

> 🔧 **模块化、跨运行时的系统级调试与内存分析平台。**
>
> 目前处于积极早期开发阶段 — **仅支持 Windows**，首先面向 Win32 用户态，内核态与远程调试已在路线图中。跨平台 GUI（Linux/macOS）计划在中期实现。

[![C++](https://img.shields.io/badge/C%2B%2B-23-blue.svg)](https://en.cppreference.com/w/cpp/23)
[![Qt](https://img.shields.io/badge/Qt-6.x-green.svg)](https://www.qt.io/)
[![Platform](https://img.shields.io/badge/platform-Windows-lightgrey.svg)](https://www.microsoft.com/windows)
[![License](https://img.shields.io/badge/license-MIT-blue.svg)](LICENSE)

> 📄 **选择语言：[English](README.md) | [中文](README_CN.md)**

---

## 🖼️ 界面预览

<!-- TODO: GUI 完善后在此处添加 GIF 演示截图 -->
<!-- 示例: ![进程页面](docs/screenshots/process_page.gif) -->

> *截图即将到来 — GUI 正在积极开发中。*

---

## 📖 概述

TraceKit 是一款采用**运行时抽象、模板驱动架构**的调试与逆向工程工具。它通过 `Runtime` 模板参数将操作系统级的后端逻辑与 GUI 界面干净地分离，使同一套代码可以面向：

- **Win32 用户态**（已实现 ✅）
- **内核驱动**（规划中 🗺️）
- **远程调试**（规划中 🗺️）

基于 **C++23** 和 **Qt 6** 构建，TraceKit 提供了一个直观的标签页界面，用于进程检查、内存十六进制转储、多级指针链解析以及基于监视的内存监控——无需编写任何脚本。

---

## 🏗️ 架构

```
┌─────────────────────────────────────────────────┐
│                   GUI (Qt 6)                     │
│   ProcessPage │ ModulePage │ HexPage │ WatchPage │
│   DisassemblyPage (占位)                         │
│         ↕ MVVM (ViewModel / Model)               │
├─────────────────────────────────────────────────┤
│           System 层（模板）                       │
│     PointerSystem<Runtime>                       │
│     HexSystem<Runtime>                           │
│         ↕ 纯计算                                  │
│     Service 层                                   │
│     PointerService / HexService                  │
├─────────────────────────────────────────────────┤
│         Session 层（模板）                        │
│     DebugSession<Runtime>                        │
│     SessionContext<Runtime>                      │
│         ↕                                        │
│     Accessor 层（模板）                           │
│     Memory │ Process │ Module │ Page             │
├─────────────────────────────────────────────────┤
│          Backend 层 (Runtime)                    │
│     ✅ Win32Runtime    (Read/WriteProcessMemory) │
│     🗺️ DriverRuntime   (内核驱动 I/O)             │
│     🗺️ RemoteRuntime   (网络协议)                 │
└─────────────────────────────────────────────────┘
```

### 核心设计原则

- **运行时抽象（Runtime Abstraction）**：所有平台相关代码都封装在 `Runtime` 类中。Accessor 和 System 是以 `Runtime` 为参数的模板类，这意味着 GUI 和业务逻辑与底层操作系统 API 完全解耦。
- **分层 MVVM**：GUI 严格遵循 Model-View-ViewModel 模式。Page 拥有 ViewModel；ViewModel 拥有 Model 并引用 `Session` 来获取数据；Page 绝不直接接触 Session。
- **Component（纯数据）**：层间通信使用纯数据结构（`PointerComponent`、`HexComponent`、`ProcessInfo`、`ModuleInfo`），不依赖 Qt 或 Win32——实现干净的分离和可测试性。
- **模板组合**：`DebugSession<Runtime>` 通过 `SessionContext` 组合了 `MemoryAccessor`、`ProcessAccessor`、`ModuleAccessor`、`PageAccessor` 以及两个 System（`PointerSystem`、`HexSystem`）。

---

## ✅ 已完成功能

### 核心基础设施

| 功能 | 状态 | 描述 |
|---------|--------|-------------|
| Win32Runtime | ✅ | `Read/WriteProcessMemory`、模块枚举、进程枚举、页面查询、进程详情（CPU、内存、优先级） |
| MemoryAccessor | ✅ | 模板 `Read<T>` / `Write<T>` + `ReadRaw` / `WriteRaw` |
| ProcessAccessor | ✅ | 进程列表、PID 查找、完整进程信息查询 |
| ModuleAccessor | ✅ | 模块列表、基址解析、地址→模块映射、版本查询 |
| PageAccessor | ✅ | 虚拟内存页面查询（基址、大小、保护属性、状态、类型） |
| PointerSystem | ✅ | 多级指针链解析，支持自动解引用 |
| HexSystem | ✅ | 内存读取 + 十六进制/ASCII 行格式化 |
| DebugSession | ✅ | 运行时初始化的会话，组合所有 Accessor + System |
| SessionContext | ✅ | 依赖注入的 Accessor 引用，供 System 使用 |
| LogService | ✅ | 滚动文件 + 控制台日志，支持级别过滤 |

### GUI（Qt 6）

| 页面 | 状态 | 核心功能 |
|------|--------|-------------|
| **ProcessPage** | ✅ | 进程列表表格，含图标、CPU/内存列，列过滤，右键菜单（结束/暂停/恢复/转储/打开位置），可配置刷新率 |
| **ModulePage** | ✅ | 模块列表，含名称/基址/大小/路径/版本，排序/过滤，双击跳转十六进制视图，右键菜单 |
| **HexPage** | ✅ | 十六进制转储，含地址列、十六进制数据、ASCII 表示；虚拟布局尺寸调整；地址跳转导航 |
| **WatchPage** | ✅ | 添加/移除监视项，多类型支持（int8–int64, uint8–uint64, float, double, string, AoB），十六进制/有符号切换，实时值刷新 |
| **DisassemblyPage** | 🚧 | 占位框——仅有 UI 外壳 |
| **AddWatchDialog** | ✅ | 功能完整的对话框：地址输入、描述、类型选择、数组/字符串长度与编码、**多级指针链**（动态偏移行与实时预览） |
| **EditWatchTypeDialog** | ✅ | 针对已有监视项的原位类型/格式编辑 |

### 指针链

| 功能 | 状态 |
|---------|--------|
| 任意深度的偏移链 | ✅ |
| 对话框中实时逐步解析预览 | ✅ |
| Read 时自动解析（如果尚未解析） | ✅ |
| 指针链地址计算服务 | ✅ |

### 测试

| 类别 | 数量 | 覆盖范围 |
|----------|-------|----------|
| **单元测试** | 3 个文件 | 十六进制格式化、十六进制服务、指针服务 |
| **集成测试** | 7 个文件（1 个禁用） | 内存/模块/页面/进程访问器、会话、HexSystem、PointerSystem；ThreadAccessor 暂未启用 |
| **测试目标** | 1 个可执行文件 | 生成多级指针链（`g_root → g_node1 → g_node2 → g_node3 → g_value`）用于实时测试 |

### 构建系统

- CMake 3.20+，基于预设的配置
- vcpkg 用于依赖管理（gtest）
- 独立目标：`tracekitcore`（静态库）、`TraceKit`（GUI 可执行文件）、`sandbox`（CLI 演示）、`unit-tests`、`integration-tests`

---

## 🗺️ 路线图（未来规划）

### 短期（进行中 / 计划中）

- [ ] **反汇编视图**：集成反汇编引擎（如 Zydis/Capstone），显示实时反汇编与指令高亮
- [ ] **线程枚举**：完成 `ThreadAccessor` 实现——枚举线程、检查寄存器、堆栈回溯
- [ ] **内存断点**：软件/硬件断点管理
- [ ] **内存搜索**：扫描进程内存中的字节模式（AoB）、字符串、整数
- [ ] **内存区域视图**：已附加进程的可视化内存映射
- [ ] **导入/导出**：导出十六进制转储、监视列表和指针链；导入已保存的会话

### 中期

- [ ] **内核模式后端**（`DriverRuntime`）：内核驱动，用于 ring-0 内存访问、进程隐藏检测和反反调试
- [ ] **远程调试**（`RemoteRuntime`）：客户端-服务器协议，用于调试远程机器上的进程
- [ ] **脚本支持**：嵌入式脚本（Lua/Python）用于自动化
- [ ] **深色/浅色主题**：基于 QSS 样式表的完整主题支持
- [ ] **跨平台 GUI**：移植至 Linux/macOS，配合平台特定的后端

### 长期

- [ ] **插件系统**：自定义分析插件的动态加载
- [ ] **x64dbg/x32dbg 兼容**：导入/导出数据库格式
- [ ] **硬件断点管理器**：DR0-DR7 寄存器管理
- [ ] **污点分析**：面向逆向工程的数据流追踪

---

## 🚀 开发入门

### 前置条件

- **Windows 10/11**（主要开发平台；支持通过 WSL2 构建）
- **Visual Studio 2022**（MSVC v143+），支持 C++23
- **CMake 3.20+**
- **Qt 6.x**（Widgets、Core、Gui、Concurrent）— 推荐使用预编译二进制；详见 [Qt 配置](#qt-配置)
- **vcpkg**（用于 gtest 及其他 C++ 依赖）
- **Git**

#### Qt 配置

TraceKit 使用环境变量来定位 Qt 安装路径，避免仓库中出现硬编码路径。

| 变量 | 用于 | 期望值 |
|----------|---------|---------------|
| `QT6_DEBUG_DIR` | Debug 预设 | 指向含 debug 库的 Qt 6 shared 构建路径 |
| `QT6_RELEASE_DIR` | Release 预设 | 指向 Qt 6 static release 构建路径 |

**两种设置方式：**

1. **持久化（推荐）：** 设置为系统/用户环境变量，使其始终可用。
2. **按终端设置：** 在手动运行 cmake 之前在终端中设置：
   ```bat
   set QT6_DEBUG_DIR=C:/your/path/to/qt6-debug
   set QT6_RELEASE_DIR=C:/your/path/to/qt6-release
   ```

项目提供的构建脚本（`script/build-debug.bat`、`script/build-release.bat`）包含默认的回退路径——如果你的 Qt 安装在其他位置，可以编辑它们，或者设置环境变量来覆盖。

> **注意：** 如果你只使用一个预设，则只需设置对应的环境变量。

### 快速构建（Windows）

```powershell
# 1. 通过 vcpkg 安装依赖
.\script\vcpkg_install.bat

# 2. 构建 Debug
.\script\build-debug.bat

# 3. 构建 Release
.\script\build-release.bat
```

### 快速构建（WSL2）

```bash
# 构建 Debug（通过 cmd.exe 调用 Windows 构建）
./script/build-wsl-debug.sh

# 构建 Release
./script/build-wsl-release.sh
```

### CMake 预设（手动）

```bash
# 配置（Debug）
cmake --preset debug

# 构建
cmake --build --preset debug

# 运行测试
cd build/debug
ctest
```

### 项目结构

```
tracekit/
├── CMakeLists.txt              # 根 CMake
├── CMakePresets.json            # 构建预设
├── vcpkg.json                   # vcpkg 清单
├── script/                      # 构建/清理脚本
├── sandbox/                     # CLI 演示程序
│   ├── main.cpp                 #   演示：指针链解析
│   └── demo.h
├── src/
│   ├── accessor/                # 模板访问器层
│   │   ├── MemoryAccessor.h
│   │   ├── ProcessAccessor.h
│   │   ├── ModuleAccessor.h
│   │   └── PageAccessor.h
│   ├── backend/                 # 运行时实现
│   │   └── Win32Runtime/
│   ├── component/               # 纯数据结构
│   │   ├── HexComponent.h
│   │   ├── PointerComponent.h
│   │   ├── ModuleInfo.h
│   │   ├── ProcessInfo.h
│   │   ├── ThreadInfo.h
│   │   └── PageComponent.h
│   ├── infra/                   # 基础设施
│   │   └── LogService.h/.cpp
│   ├── service/                 # 纯计算服务
│   │   ├── HexService.h/.cpp
│   │   └── PointerService.h/.cpp
│   ├── session/                 # 会话层
│   │   ├── DebugSession.h
│   │   ├── SessionContext.h
│   │   ├── SessionTypes.h
│   │   └── SessionTags.h
│   ├── system/                  # 子系统层
│   │   ├── PointerSystem.h
│   │   └── HexSystem.h
│   └── app/gui/                 # Qt 6 GUI
│       ├── main.cpp
│       ├── mainwindow.h/.cpp
│       ├── pages/               #   页面
│       ├── viewmodels/          #   视图模型
│       ├── models/              #   数据模型
│       ├── dialogs/             #   对话框
│       ├── widgets/             #   自定义组件/委托
│       └── styles/              #   QSS 样式表
└── test/
    ├── unit/                    # 单元测试（无需运行中的进程）
    ├── integration/             # 集成测试（需要 TestTarget.exe）
    │   ├── accessor/
    │   ├── session/
    │   └── system/
    └── target/                  # 测试目标可执行文件
```

---

## 🧪 运行测试

```bash
# 1. 启动测试目标（在单独的终端中）
./build/debug/test/target/TestTarget.exe

# 2. 运行单元测试
./build/debug/test/unit/unit-tests.exe

# 3. 运行集成测试（需要 TestTarget.exe 正在运行）
./build/debug/test/integration/integration-tests.exe

# 或者通过 ctest
cd build/debug
ctest -R UnitTests
ctest -R IntegrationTests
```

---

## 🤝 参与贡献

TraceKit 处于早期积极开发阶段。欢迎贡献！

### 需要帮助的方向

- **反汇编引擎集成**（Zydis 或 Capstone）
- **内核驱动开发**（Windows 内核模式）
- **GUI 打磨**：主题支持、无障碍访问、用户体验改进
- **跨平台后端**：Linux `/proc/pid/mem`、macOS `mach_vm_read`
- **文档**：代码注释、架构文档、API 参考
- **测试覆盖**：尤其是指针链解析和十六进制格式化的边界情况

### 开发流程

1. Fork 本仓库
2. 创建功能分支（`feat/my-feature`）
3. 遵循现有代码风格和架构模式
4. 为新功能添加测试
5. 向 `dev` 分支提交 PR

---

## 📄 许可证

本项目采用 MIT 许可证 — 详见 [LICENSE](LICENSE)。

---

<p align="center">
  <sub>为逆向工程与安全研究社区，用 ❤️ 构建。</sub>
</p>
