// PointerChainViewModel.h
#pragma once
#include <vector>
#include <cstdint>

namespace tracekit { namespace gui { class WatchViewModel; } }

struct PointerStep {
    uintptr_t input = 0;
    uintptr_t offset = 0;
    uintptr_t physical = 0;
    uintptr_t deref = 0;
    bool ok = false;
};

class PointerChainViewModel {
public:
    std::vector<PointerStep> compute(
        uintptr_t base,
        const std::vector<uintptr_t>& offsets,
        tracekit::gui::WatchViewModel* vm);
};
