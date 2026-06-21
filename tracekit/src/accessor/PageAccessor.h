#pragma once
#include <windows.h>
#include <cstdint>
#include "component/PageComponent.h"

namespace tracekit {

template<class Runtime>
class PageAccessor {
public:
    explicit PageAccessor(Runtime& rt)
        : runtime_(rt)
    {
    }

    // 查询整个内存页信息

    bool Query(PageComponent& comp) {
        return runtime_.QueryPage(comp);
    }

    // 查询保护属性
    bool QueryProtection(uintptr_t addr, std::uint32_t& protectOut) {
        return runtime_.QueryProtection(addr, protectOut);
    }

    // 修改保护属性（如果 Runtime 支持）
    bool SetProtection(uintptr_t addr, size_t size, std::uint32_t newProtect, std::uint32_t& oldProtect) {
        return runtime_.SetProtection(addr, size, newProtect, oldProtect);
    }

private:
    Runtime& runtime_;
};

} // namespace tracekit
