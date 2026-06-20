#include <windows.h>
#include <cstdint>

extern "C" {
    __declspec(dllexport) int g_int = 12345;
    __declspec(dllexport) float g_float = 3.14f;
    __declspec(dllexport) double g_double = 6.28;
}

int main() {
    while (true) {
        Sleep(1000);
    }
}
