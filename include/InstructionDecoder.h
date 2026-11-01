#pragma once
#include "Instruction.h"
#include <memory>
#include <string>

namespace vole {
class InstructionDecoder {
public:
    static std::unique_ptr<Instruction> decode(Byte high, Byte low);
    static std::unique_ptr<Instruction> decodeHex(const std::string& hex4);
};
}
