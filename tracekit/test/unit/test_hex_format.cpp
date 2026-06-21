#include <gtest/gtest.h>
#include <vector>
#include <cstdint>

#include "service/HexService.h"

using namespace tracekit;

// -----------------------------
// 测试 ToHexString：基础字节
// -----------------------------
TEST(HexFormatTest, ToHexStringBasic)
{
    std::vector<uint8_t> line = { 0x41, 0x42, 0x43 }; // A B C

    std::string hexStr = HexService::ToHexString(line);

    EXPECT_EQ(hexStr, "41 42 43");
}

// -----------------------------
// 测试 ToHexString：空输入
// -----------------------------
TEST(HexFormatTest, ToHexStringEmpty)
{
    std::vector<uint8_t> line = {};

    std::string hexStr = HexService::ToHexString(line);

    EXPECT_EQ(hexStr, "");
}

// -----------------------------
// 测试 ToHexString：包含 0x00 和 0xFF
// -----------------------------
TEST(HexFormatTest, ToHexStringWithSpecialBytes)
{
    std::vector<uint8_t> line = { 0x00, 0xFF, 0x7F };

    std::string hexStr = HexService::ToHexString(line);

    EXPECT_EQ(hexStr, "00 FF 7F");
}

// -----------------------------
// 测试 ToAsciiString：基础字节
// -----------------------------
TEST(HexFormatTest, ToAsciiStringBasic)
{
    std::vector<uint8_t> line = { 'A', 'B', 'C' };

    std::string asciiStr = HexService::ToAsciiString(line);

    EXPECT_EQ(asciiStr, "ABC");
}

// -----------------------------
// 测试 ToAsciiString：不可打印字符
// -----------------------------
TEST(HexFormatTest, ToAsciiStringNonPrintable)
{
    std::vector<uint8_t> line = { 0x00, 0x1F, 0x7F, 0xFF };

    std::string asciiStr = HexService::ToAsciiString(line);

    EXPECT_EQ(asciiStr, "....");
}

// -----------------------------
// 测试 ToAsciiString：混合字符
// -----------------------------
TEST(HexFormatTest, ToAsciiStringMixed)
{
    std::vector<uint8_t> line = { 'A', 0x00, 'B', 0xFF, 'C' };

    std::string asciiStr = HexService::ToAsciiString(line);

    EXPECT_EQ(asciiStr, "A.B.C");
}

// -----------------------------
// 测试 ToAsciiString：空输入
// -----------------------------
TEST(HexFormatTest, ToAsciiStringEmpty)
{
    std::vector<uint8_t> line = {};

    std::string asciiStr = HexService::ToAsciiString(line);

    EXPECT_EQ(asciiStr, "");
}
