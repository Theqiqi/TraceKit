// PointerChainViewModel.cpp
#include "PointerChainViewModel.h"
#include "viewmodels/WatchViewModel.h"

#include <QDebug>   // 文件顶部添加

std::vector<PointerStep> PointerChainViewModel::compute(
    uintptr_t base,
    const std::vector<uintptr_t>& offsets,
    tracekit::gui::WatchViewModel* vm)
{
    std::vector<PointerStep> result;
    if (!vm || offsets.empty()) return result;

    bool ok = false;
    uintptr_t current = vm->readPointerValue(base, &ok);
    if (!ok) {
        // 基址解引用失败，所有偏移步骤都应为失败，但仍生成对应数量的步骤
        for (auto off : offsets) {
            PointerStep s;
            s.input = 0;
            s.offset = off;
            s.physical = 0;
            s.deref = 0;
            s.ok = false;
            result.push_back(s);
        }
        std::reverse(result.begin(), result.end());
        return result;
    }

    std::vector<PointerStep> forwardSteps;
    for (size_t i = 0; i < offsets.size(); ++i) {
        PointerStep s;
        s.input = current;
        s.offset = offsets[i];
        s.physical = s.input + s.offset;
        s.deref = vm->readPointerValue(s.physical, &s.ok);
        forwardSteps.push_back(s);

        if (s.ok)
            current = s.deref;
        else
            current = 0;   // 失败后，后续步骤 input 置零，标记无效
    }

    // 反转以满足 UI 倒序要求
    for (int i = forwardSteps.size() - 1; i >= 0; --i)
        result.push_back(forwardSteps[i]);

    return result;
}