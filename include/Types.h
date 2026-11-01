#pragma once
#include <array>
#include <cstdint>
#include <string>
#include <vector>

namespace vole {
using Byte = std::uint8_t;
using Word = std::uint16_t;
constexpr int REGISTER_COUNT = 16;
constexpr int MEMORY_SIZE = 256;
inline std::string hexByte(Byte value) {
    const char* digits = "0123456789ABCDEF";
    std::string result(2, '0');
    result[0] = digits[(value >> 4) & 0xF];
    result[1] = digits[value & 0xF];
    return result;
}
}
