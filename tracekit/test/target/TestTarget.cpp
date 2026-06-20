#include <windows.h>
#include <cstdint>
#include <iostream>
#include <iomanip>

struct Node {
    std::uint8_t pad[0x10]; // 让 next 固定在偏移 0x10
    void* next;
};

extern "C" {

    // 最终值
    __declspec(dllexport) std::uint32_t g_value = 0x12345678;

    // 三个节点，形成多级指针链
    __declspec(dllexport) Node g_node3 = { {}, &g_value };
    __declspec(dllexport) Node g_node2 = { {}, &g_node3 };
    __declspec(dllexport) Node g_node1 = { {}, &g_node2 };

    // 起始指针（如果你想从 &g_root 开始也可以）
    __declspec(dllexport) Node* g_root = &g_node1;

}

static void PrintLayout()
{
    HMODULE hMod = GetModuleHandleW(nullptr);
    auto base = reinterpret_cast<std::uintptr_t>(hMod);

    auto addr_value = reinterpret_cast<std::uintptr_t>(&g_value);
    auto addr_n1 = reinterpret_cast<std::uintptr_t>(&g_node1);
    auto addr_n2 = reinterpret_cast<std::uintptr_t>(&g_node2);
    auto addr_n3 = reinterpret_cast<std::uintptr_t>(&g_node3);
    auto addr_root = reinterpret_cast<std::uintptr_t>(&g_root);

    std::cout << std::hex << std::showbase;

    std::cout << "ModuleBase        : " << base << "\n";
    std::cout << "g_value           : " << addr_value
        << " (RVA = " << (addr_value - base) << ")\n";

    std::cout << "g_node1           : " << addr_n1
        << " (RVA = " << (addr_n1 - base) << ")\n";
    std::cout << "g_node2           : " << addr_n2
        << " (RVA = " << (addr_n2 - base) << ")\n";
    std::cout << "g_node3           : " << addr_n3
        << " (RVA = " << (addr_n3 - base) << ")\n";

    std::cout << "g_root (&g_node1*): " << addr_root
        << " (RVA = " << (addr_root - base) << ")\n";

    std::cout << "offsetof(Node, next) = "
        << offsetof(Node, next) << "\n";

    std::cout << std::dec;
}

int main()
{
    AllocConsole();
    freopen("CONOUT$", "w", stdout);

    PrintLayout();

    // 保持进程存活，方便外部附加 / 读内存
    while (true) {
        Sleep(1000);
    }
}
