#include <gtest/gtest.h>

#include "component/PointerComponent.h"
#include "service/PointerService.h"

using namespace tracekit;

// -----------------------------
// 基础测试：两个偏移
// -----------------------------
TEST(PointerServiceTest, BasicTwoOffsets)
{
    PointerComponent comp;
    comp.base = 0x1000;
    comp.offsets = { 0x10, 0x20 };

    auto chain = PointerService::ComputeAddressChain(comp);

    ASSERT_EQ(chain.size(), 2);
    EXPECT_EQ(chain[0], 0x1000 + 0x10);
    EXPECT_EQ(chain[1], 0x1000 + 0x10 + 0x20); // 累加逻辑
}

// -----------------------------
// 空偏移链
// -----------------------------
TEST(PointerServiceTest, EmptyOffsets)
{
    PointerComponent comp;
    comp.base = 0x2000;
    comp.offsets = {};

    auto chain = PointerService::ComputeAddressChain(comp);

    EXPECT_TRUE(chain.empty());
}

// -----------------------------
// 单偏移
// -----------------------------
TEST(PointerServiceTest, SingleOffset)
{
    PointerComponent comp;
    comp.base = 0x3000;
    comp.offsets = { 0x88 };

    auto chain = PointerService::ComputeAddressChain(comp);

    ASSERT_EQ(chain.size(), 1);
    EXPECT_EQ(chain[0], 0x3000 + 0x88);
}

// -----------------------------
// 多级偏移链
// -----------------------------
TEST(PointerServiceTest, MultipleOffsets)
{
    PointerComponent comp;
    comp.base = 0x5000;
    comp.offsets = { 0x8, 0x18, 0x30 };

    auto chain = PointerService::ComputeAddressChain(comp);

    ASSERT_EQ(chain.size(), 3);
    EXPECT_EQ(chain[0], 0x5000 + 0x8);
    EXPECT_EQ(chain[1], 0x5000 + 0x8 + 0x18);       // 累加
    EXPECT_EQ(chain[2], 0x5000 + 0x8 + 0x18 + 0x30); // 累加
}

// -----------------------------
// 大地址 + 大偏移（测试溢出行为）
// -----------------------------
TEST(PointerServiceTest, LargeAddressAndOffsets)
{
    PointerComponent comp;
    comp.base = 0xFFFFFFFF00000000ULL;
    comp.offsets = { 0x100, 0x200 };

    auto chain = PointerService::ComputeAddressChain(comp);

    ASSERT_EQ(chain.size(), 2);
    EXPECT_EQ(chain[0], 0xFFFFFFFF00000000ULL + 0x100);
    EXPECT_EQ(chain[1], 0xFFFFFFFF00000000ULL + 0x100 + 0x200); // 累加
}
