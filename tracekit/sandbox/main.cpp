#include <iostream>
#include <iomanip>
#include <cstdint>
#include "session/DebugSession.h"
#include "backend/Win32Runtime/Win32Runtime.h"
#include "system/HexSystem.h"
#include "component/HexComponent.h"

using namespace tracekit;

// 读取某地址的 4 字节（uint32_t）
void ReadU32(DebugSession<Win32Runtime>& session, uintptr_t address)
{
    uint32_t value = 0;

    // 直接使用 MemoryAccessor
    auto& mem = session.Ctx().Memory();

    if (!mem.Read(address, value)) {
        std::cout << "ReadU32: 读取失败\n";
        return;
    }

    std::cout << "ReadU32: [0x"
        << std::hex << address
        << "] = 0x"
        << value
        << std::dec << " (" << value << ")\n";
}

// -------------------------
// 独立出来的 HexView 函数
// -------------------------
void DumpHex(DebugSession<Win32Runtime>& session, uintptr_t address, size_t count)
{
    auto& hex = session.Hex();

    HexComponent comp;
    comp.address = address;
    comp.count = count;

    if (!hex.Read(comp)) {
        std::cout << "HexView: 读取内存失败\n";
        return;
    }

    auto lines = hex.GetLines(comp);

    uintptr_t lineAddr = comp.address;

    for (auto& line : lines) {
        std::string hexStr = hex.GetHexString(line);
        std::string asciiStr = hex.GetAsciiString(line);

        std::cout << std::hex << lineAddr << "  "
            << hexStr << " | "
            << asciiStr << "\n";

        lineAddr += line.size();
    }
}

// -------------------------
// main 函数
// -------------------------
int main() {
    DWORD pid = 27964;

    DebugSession<Win32Runtime> session(pid);
    // 调用读取 4 字节
    ReadU32(session, 0x00007FF72D900180);
    // 调用独立的 HexView 函数
    DumpHex(session, 0x00007FF72D900180, 256);

    return 0;
}
