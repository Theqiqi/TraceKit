#include <gtest/gtest.h>

#include "component/PointerComponent.h"
#include "service/PointerService.h"

using namespace tracekit;

// -----------------------------
// 基础测试：两个偏移
// -----------------------------
TEST(PointerServiceTest, ComputeAddressChainBasic)
{
    PointerComponent comp;
    comp.base = 0x1000;
    comp.offsets = { 0x10, 0x20 };

    auto chain = PointerService::ComputeAddressChain(comp);

    ASSERT_EQ(chain.size(), 2);
    EXPECT_EQ(chain[0], 0x1010);
    EXPECT_EQ(chain[1], 0x1030);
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
    EXPECT_EQ(chain[1], 0x5000 + 0x18);
    EXPECT_EQ(chain[2], 0x5000 + 0x30);
}

// -----------------------------
// 大数偏移（测试溢出行为）
// -----------------------------
TEST(PointerServiceTest, LargeOffsets)
{
    PointerComponent comp;
    comp.base = 0xFFFFFFFF00000000ULL;
    comp.offsets = { 0x100, 0x200 };

    auto chain = PointerService::ComputeAddressChain(comp);

    ASSERT_EQ(chain.size(), 2);
    EXPECT_EQ(chain[0], 0xFFFFFFFF00000100ULL);
    EXPECT_EQ(chain[1], 0xFFFFFFFF00000200ULL);
}
