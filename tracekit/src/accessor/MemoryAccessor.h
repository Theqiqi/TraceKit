#pragma once
#include <cstdint>
#include <functional>

namespace tracekit {

template<class Runtime>
class MemoryAccessor {
public:
    explicit MemoryAccessor(Runtime& rt)
        : runtime_(rt)
    {
        bind_impl();
    }

    // 模板读写接口
    template<typename T>
    bool Read(uintptr_t address, T& value) {
        return ReadRaw(address, &value, sizeof(T));
    }

    template<typename T>
    bool Write(uintptr_t address, const T& value) {
        return WriteRaw(address, &value, sizeof(T));
    }

    // 原始读写接口
    bool ReadRaw(uintptr_t addr, void* buf, size_t size) {
        return read_impl_(addr, buf, size);
    }

    bool WriteRaw(uintptr_t addr, const void* buf, size_t size) {
        return write_impl_(addr, buf, size);
    }

private:
    Runtime& runtime_;

    std::function<bool(uintptr_t, void*, size_t)> read_impl_;
    std::function<bool(uintptr_t, const void*, size_t)> write_impl_;

    void bind_impl() {
        read_impl_ = [this](uintptr_t a, void* b, size_t s) {
            return runtime_.DoReadRaw(a, b, s);
            };
        write_impl_ = [this](uintptr_t a, const void* b, size_t s) {
            return runtime_.DoWriteSafe(a, b, s);   // 默认安全写入
            };
    }

};

} // namespace tracekit
