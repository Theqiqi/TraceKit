#include <gtest/gtest.h>
#include <vector>
#include <cstdint>

#include "service/HexService.h"
#include "component/HexComponent.h"

using namespace tracekit;

// -----------------------------
// 测试 SplitLines（按 16 字节分行）
// -----------------------------
TEST(HexServiceTest, SplitLines32Bytes)
{
    HexComponent comp;
    comp.bytes.resize(32, 0x41); // 32 个 'A'

    auto lines = HexService::SplitLines(comp);

    ASSERT_EQ(lines.size(), 2);
    EXPECT_EQ(lines[0].size(), 16);
    EXPECT_EQ(lines[1].size(), 16);
}

// -----------------------------
// 测试 SplitLines（不足 16 字节）
// -----------------------------
TEST(HexServiceTest, SplitLinesNotFull)
{
    HexComponent comp;
    comp.bytes = { 0x41, 0x42, 0x43 }; // 'A', 'B', 'C'

    auto lines = HexService::SplitLines(comp);

    ASSERT_EQ(lines.size(), 1);
    EXPECT_EQ(lines[0].size(), 3);
}

// -----------------------------
// 测试 ToHexString
// -----------------------------
TEST(HexServiceTest, ToHexString)
{
    std::vector<uint8_t> line = { 0x41, 0x42, 0x43 }; // A B C

    std::string hexStr = HexService::ToHexString(line);

    EXPECT_EQ(hexStr, "41 42 43");
}

// -----------------------------
// 测试 ToAsciiString
// -----------------------------
TEST(HexServiceTest, ToAsciiString)
{
    std::vector<uint8_t> line = { 0x41, 0x42, 0x43, 0x00, 0xFF };

    std::string asciiStr = HexService::ToAsciiString(line);

    // 0x41='A', 0x42='B', 0x43='C', 0x00='.', 0xFF='.'
    EXPECT_EQ(asciiStr, "ABC..");
}
