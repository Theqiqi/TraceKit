#pragma once
#include <string>
#include <cstdint>

namespace tracekit {

    struct ModuleInfo {
        uintptr_t base = 0;
        size_t size = 0;
        std::wstring name;
        std::wstring path;
    };

} // namespace tracekit
