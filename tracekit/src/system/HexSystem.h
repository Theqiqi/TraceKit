#pragma once
#include <vector>
#include <cstdint>

#include "component/HexComponent.h"
#include "service/HexService.h"
#include "session/SessionContext.h" 

namespace tracekit {

template<class Runtime>
class HexSystem {
public:
    explicit HexSystem(SessionContext<Runtime>& ctx)
        : ctx_(ctx) {
    }

    // 读取内存到 HexComponent.bytes
    bool Read(HexComponent& comp) {
        auto* mem = ctx_.memory;   // MemoryAccessorBase*
        if (!mem) return false;

        comp.bytes.resize(comp.count);
        if (!mem->ReadRaw(comp.address, comp.bytes.data(), comp.count)) {
            comp.bytes.clear();
            return false;
        }
        return true;
    }

    // 获取 16 字节分行（纯算法）
    std::vector<std::vector<uint8_t>> GetLines(const HexComponent& comp) {
        return HexService::SplitLines(comp);
    }

    // 获取某一行的 hex 字符串
    std::string GetHexString(const std::vector<uint8_t>& line) {
        return HexService::ToHexString(line);
    }

    // 获取某一行的 ASCII 字符串
    std::string GetAsciiString(const std::vector<uint8_t>& line) {
        return HexService::ToAsciiString(line);
    }

private:
    SessionContext<Runtime>& ctx_;
};

} // namespace tracekit
