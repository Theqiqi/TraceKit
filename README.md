# TraceKit

> 🔧 **A modular, cross-runtime system-level debugging and memory analysis platform.**
>
> Currently in active early development — **Windows-only** for now, targeting Win32 user-mode first, with kernel-mode and remote debugging on the roadmap. Cross-platform GUI (Linux/macOS) is planned for the mid-term.

[![C++](https://img.shields.io/badge/C%2B%2B-23-blue.svg)](https://en.cppreference.com/w/cpp/23)
[![Qt](https://img.shields.io/badge/Qt-6.x-green.svg)](https://www.qt.io/)
[![Platform](https://img.shields.io/badge/platform-Windows-lightgrey.svg)](https://www.microsoft.com/windows)
[![License](https://img.shields.io/badge/license-MIT-blue.svg)](LICENSE)

> 📄 **Read this in: [English](README.md) | [中文](README_CN.md)**

---

## 🖼️ Screenshots

<!-- TODO: Add GIF demo screenshots here once the GUI is polished -->
<!-- Example: ![Process Page](docs/screenshots/process_page.gif) -->

> *Screenshots coming soon — the GUI is under active development.*

---

## 📖 Overview

TraceKit is a debugging and reverse-engineering tool designed with a **runtime-abstracted, template-driven architecture**. It cleanly separates OS-level backend logic from the GUI via a `Runtime` template parameter, enabling the same codebase to target:

- **Win32 user-mode** (implemented ✅)
- **Kernel driver** (planned 🗺️)
- **Remote debugging** (planned 🗺️)

Built with **C++23** and **Qt 6**, TraceKit provides an intuitive tabbed interface for process inspection, memory hex-dumping, multi-level pointer chain resolution, and watch-based memory monitoring — all without writing a single script.

---

## 🏗️ Architecture

```
┌─────────────────────────────────────────────────┐
│                   GUI (Qt 6)                     │
│   ProcessPage │ ModulePage │ HexPage │ WatchPage │
│   DisassemblyPage (stub)                        │
│         ↕ MVVM (ViewModel / Model)               │
├─────────────────────────────────────────────────┤
│           System Layer (template)                │
│     PointerSystem<Runtime>                       │
│     HexSystem<Runtime>                           │
│         ↕ pure computation                       │
│     Service Layer                                │
│     PointerService / HexService                  │
├─────────────────────────────────────────────────┤
│         Session Layer (template)                 │
│     DebugSession<Runtime>                        │
│     SessionContext<Runtime>                      │
│         ↕                                        │
│     Accessor Layer (template)                    │
│     Memory │ Process │ Module │ Page             │
├─────────────────────────────────────────────────┤
│          Backend Layer (Runtime)                 │
│     ✅ Win32Runtime    (Read/WriteProcessMemory) │
│     🗺️ DriverRuntime   (kernel driver I/O)       │
│     🗺️ RemoteRuntime   (network protocol)        │
└─────────────────────────────────────────────────┘
```

### Key Design Principles

- **Runtime Abstraction**: All platform-sensitive code lives in a `Runtime` class. Accessors and Systems are templates parameterized on `Runtime`, meaning the GUI and business logic are entirely decoupled from the underlying OS API.
- **Layered MVVM**: The GUI follows a strict Model-View-ViewModel pattern. Pages own ViewModels; ViewModels own Models and reference `Session` for data; Pages never touch Session directly.
- **Component (Pure Data)**: Inter-layer communication uses plain structs (`PointerComponent`, `HexComponent`, `ProcessInfo`, `ModuleInfo`) with zero Qt or Win32 dependency — enabling clean separation and testability.
- **Template Composition**: `DebugSession<Runtime>` composes `MemoryAccessor`, `ProcessAccessor`, `ModuleAccessor`, `PageAccessor`, and the two Systems (`PointerSystem`, `HexSystem`) via `SessionContext`.

---

## ✅ What's Been Done

### Core Infrastructure

| Feature | Status | Description |
|---------|--------|-------------|
| Win32Runtime | ✅ | `Read/WriteProcessMemory`, module enumeration, process enumeration, page query, process details (CPU, memory, priority) |
| MemoryAccessor | ✅ | Templated `Read<T>` / `Write<T>` + `ReadRaw` / `WriteRaw` |
| ProcessAccessor | ✅ | Process listing, PID lookup, full process info query |
| ModuleAccessor | ✅ | Module listing, base address resolution, address→module mapping, version query |
| PageAccessor | ✅ | Virtual memory page query (base, size, protection, state, type) |
| PointerSystem | ✅ | Multi-level pointer chain resolution with automatic dereference |
| HexSystem | ✅ | Memory reading + hex/ASCII line formatting |
| DebugSession | ✅ | Runtime-initialized session composing all accessors + systems |
| SessionContext | ✅ | Dependency-injected accessor references for Systems |
| LogService | ✅ | Rotating file + console logging with level filtering |

### GUI (Qt 6)

| Page | Status | Key Features |
|------|--------|-------------|
| **ProcessPage** | ✅ | Process list table with icons, CPU/memory columns, column filtering, context menu (kill/suspend/resume/dump/open location), configurable refresh rate |
| **ModulePage** | ✅ | Module list with name/base/size/path/version, sorting/filtering, double-click to jump to hex view, context menu |
| **HexPage** | ✅ | Hex dump with address column, hex data, ASCII representation; virtual layout sizing; address jump navigation |
| **WatchPage** | ✅ | Add/remove watch entries, multi-type support (int8–int64, uint8–uint64, float, double, string, AoB), hex/signed toggle, live value refresh |
| **DisassemblyPage** | 🚧 | Placeholder stub — UI shell only |
| **AddWatchDialog** | ✅ | Full-featured dialog: address input, description, type selection, array/string length & encoding, **multi-level pointer chain** with dynamic offset rows and live preview |
| **EditWatchTypeDialog** | ✅ | In-place type/format editing for existing watch entries |

### Pointer Chain

| Feature | Status |
|---------|--------|
| Arbitrary-depth offset chains | ✅ |
| Live step-by-step resolution preview in dialog | ✅ |
| Auto-resolve on Read if not yet resolved | ✅ |
| Pointer chain address computation service | ✅ |

### Testing

| Category | Count | Coverage |
|----------|-------|----------|
| **Unit Tests** | 3 files | Hex format, hex service, pointer service |
| **Integration Tests** | 7 files (1 disabled) | Memory/Module/Page/Process accessors, Session, HexSystem, PointerSystem; ThreadAccessor disabled pending implementation |
| **Test Target** | 1 executable | Generates a multi-level pointer chain (`g_root → g_node1 → g_node2 → g_node3 → g_value`) for live testing |

### Build System

- CMake 3.20+ with preset-based configuration
- vcpkg for dependency management (gtest)
- Separate targets: `tracekitcore` (static lib), `TraceKit` (GUI executable), `sandbox` (CLI demo), `unit-tests`, `integration-tests`

---

## 🗺️ Roadmap (What's Coming)

### Short-term (in progress / planned)

- [ ] **Disassembly view**: Integrate a disassembly engine (e.g., Zydis/Capstone) to display real-time disassembly with instruction highlighting
- [ ] **Thread enumeration**: Complete `ThreadAccessor` implementation — enumerate threads, inspect registers, stack trace
- [ ] **Memory breakpoints**: Software/hardware breakpoint management
- [ ] **Memory search**: Scan process memory for byte patterns (AoB), strings, integers
- [ ] **Memory region view**: Visual memory map of the attached process
- [ ] **Export/import**: Export hex dump, watch list, and pointer chains; import saved sessions

### Mid-term

- [ ] **Kernel-mode backend** (`DriverRuntime`): Kernel driver for ring-0 memory access, process hiding detection, and anti-anti-debug
- [ ] **Remote debugging** (`RemoteRuntime`): Client-server protocol for debugging processes on remote machines
- [ ] **Scripting support**: Embedded scripting (Lua/Python) for automation
- [ ] **Dark/Light theme**: Full theme support with QSS stylesheets
- [ ] **Cross-platform GUI**: Port to Linux/macOS with platform-specific backends

### Long-term

- [ ] **Plugin system**: Dynamic loading of custom analysis plugins
- [ ] **x64dbg/x32dbg compatibility**: Import/export database formats
- [ ] **Hardware breakpoint manager**: DR0-DR7 register management
- [ ] **Taint analysis**: Data flow tracking for reverse engineering

---

## 🚀 Getting Started (Development)

### Prerequisites

- **Windows 10/11** (primary dev platform; WSL2 supported for building)
- **Visual Studio 2022** (MSVC v143+) with C++23 support
- **CMake 3.20+**
- **Qt 6.x** (Widgets, Core, Gui, Concurrent) — prebuilt binaries recommended; see [Qt setup](#qt-setup) below
- **vcpkg** (for gtest and other C++ dependencies)
- **Git**

#### Qt Setup

TraceKit uses environment variables to locate Qt installations, avoiding hardcoded paths in the repository.

| Variable | Used by | Expected value |
|----------|---------|---------------|
| `QT6_DEBUG_DIR` | Debug preset | Path to a shared Qt 6 build with debug libs |
| `QT6_RELEASE_DIR` | Release preset | Path to a static Qt 6 release build |

**Two ways to set them:**

1. **Persistent (recommended):** Set as system/user environment variables so they're always available.
2. **Per-shell:** Set in your terminal before running cmake manually:
   ```bat
   set QT6_DEBUG_DIR=C:/your/path/to/qt6-debug
   set QT6_RELEASE_DIR=C:/your/path/to/qt6-release
   ```

The provided build scripts (`script/build-debug.bat`, `script/build-release.bat`) include default fallback paths — edit them if your Qt is installed elsewhere, or set the env vars to override.

> **Note:** If you only use one preset, you only need the corresponding env var.

### Quick Build (Windows)

```powershell
# 1. Install dependencies via vcpkg
.\script\vcpkg_install.bat

# 2. Build Debug
.\script\build-debug.bat

# 3. Build Release
.\script\build-release.bat
```

### Quick Build (WSL2)

```bash
# Build Debug (invokes Windows build via cmd.exe)
./script/build-wsl-debug.sh

# Build Release
./script/build-wsl-release.sh
```

### CMake Presets (Manual)

```bash
# Configure (Debug)
cmake --preset debug

# Build
cmake --build --preset debug

# Run tests
cd build/debug
ctest
```

### Project Structure

```
tracekit/
├── CMakeLists.txt              # Root CMake
├── CMakePresets.json            # Build presets
├── vcpkg.json                   # vcpkg manifest
├── script/                      # Build/clean scripts
├── sandbox/                     # CLI demo program
│   ├── main.cpp                 #   Demo: pointer chain resolution
│   └── demo.h
├── src/
│   ├── accessor/                # Template accessor layer
│   │   ├── MemoryAccessor.h
│   │   ├── ProcessAccessor.h
│   │   ├── ModuleAccessor.h
│   │   └── PageAccessor.h
│   ├── backend/                 # Runtime implementations
│   │   └── Win32Runtime/
│   ├── component/               # Pure data structs
│   │   ├── HexComponent.h
│   │   ├── PointerComponent.h
│   │   ├── ModuleInfo.h
│   │   ├── ProcessInfo.h
│   │   ├── ThreadInfo.h
│   │   └── PageComponent.h
│   ├── infra/                   # Infrastructure
│   │   └── LogService.h/.cpp
│   ├── service/                 # Pure computation services
│   │   ├── HexService.h/.cpp
│   │   └── PointerService.h/.cpp
│   ├── session/                 # Session layer
│   │   ├── DebugSession.h
│   │   ├── SessionContext.h
│   │   ├── SessionTypes.h
│   │   └── SessionTags.h
│   ├── system/                  # Subsystem layer
│   │   ├── PointerSystem.h
│   │   └── HexSystem.h
│   └── app/gui/                 # Qt 6 GUI
│       ├── main.cpp
│       ├── mainwindow.h/.cpp
│       ├── pages/               #   Pages
│       ├── viewmodels/          #   ViewModels
│       ├── models/              #   Models
│       ├── dialogs/             #   Dialogs
│       ├── widgets/             #   Custom widgets/delegates
│       └── styles/              #   QSS stylesheets
└── test/
    ├── unit/                    # Unit tests (no live process needed)
    ├── integration/             # Integration tests (require TestTarget.exe)
    │   ├── accessor/
    │   ├── session/
    │   └── system/
    └── target/                  # Test target executable
```

---

## 🧪 Running Tests

```bash
# 1. Start the test target (in a separate terminal)
./build/debug/test/target/TestTarget.exe

# 2. Run unit tests
./build/debug/test/unit/unit-tests.exe

# 3. Run integration tests (requires TestTarget.exe running)
./build/debug/test/integration/integration-tests.exe

# Or via ctest
cd build/debug
ctest -R UnitTests
ctest -R IntegrationTests
```

---

## 🤝 Contributing

TraceKit is in early, active development. Contributions are welcome!

### Areas That Need Help

- **Disassembly engine integration** (Zydis or Capstone)
- **Kernel driver development** (Windows kernel-mode)
- **GUI polish**: theme support, accessibility, UX improvements
- **Cross-platform backend**: Linux `/proc/pid/mem`, macOS `mach_vm_read`
- **Documentation**: code comments, architecture docs, API references
- **Test coverage**: especially edge cases in pointer chain resolution and hex formatting

### Development Workflow

1. Fork the repository
2. Create a feature branch (`feat/my-feature`)
3. Follow the existing code style and architecture patterns
4. Add tests for new functionality
5. Submit a PR to the `dev` branch

---

## 📄 License

This project is licensed under the MIT License — see [LICENSE](LICENSE) for details.

---

<p align="center">
  <sub>Built with ❤️ for the reverse engineering and security research community.</sub>
</p>
