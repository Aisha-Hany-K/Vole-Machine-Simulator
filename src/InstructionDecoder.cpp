#include "vole/InstructionDecoder.h"
#include <stdexcept>
#include <cctype>

namespace vole {
std::unique_ptr<Instruction> InstructionDecoder::decode(Byte high, Byte low) {
    Word w = static_cast<Word>((high << 8) | low);
    int op = (w >> 12) & 0xF;
    switch (op) {
        case 0x1: return std::make_unique<LoadInstruction>(w);
        case 0x2: return std::make_unique<LoadImmediateInstruction>(w);
        case 0x3: return std::make_unique<StoreInstruction>(w);
        case 0x4:
            if (((w >> 8) & 0xF) != 0) throw std::runtime_error("Invalid 40RS: second nibble must be 0.");
            return std::make_unique<MoveInstruction>(w);
        case 0x5: return std::make_unique<AddInstruction>(w);
        case 0x6: return std::make_unique<FloatAddInstruction>(w);
        case 0x7: return std::make_unique<OrInstruction>(w);
        case 0x8: return std::make_unique<AndInstruction>(w);
        case 0x9: return std::make_unique<XorInstruction>(w);
        case 0xA:
            if (((w >> 4) & 0xF) != 0) throw std::runtime_error("Invalid AR0X: third nibble must be 0.");
            return std::make_unique<RotateInstruction>(w);
        case 0xB: return std::make_unique<JumpInstruction>(w);
        case 0xC:
            if ((w & 0x0FFF) != 0) throw std::runtime_error("Invalid HALT: expected C000.");
            return std::make_unique<HaltInstruction>(w);
        default: throw std::runtime_error("Unsupported Vole opcode.");
    }
}
std::unique_ptr<Instruction> InstructionDecoder::decodeHex(const std::string& text) {
    if (text.size() != 4) throw std::runtime_error("Instruction must contain exactly four hexadecimal digits.");
    for (char ch : text)
        if (!std::isxdigit(static_cast<unsigned char>(ch)))
            throw std::runtime_error("Instruction contains a non-hexadecimal character.");
    unsigned int value = static_cast<unsigned int>(std::stoul(text, nullptr, 16));
    return decode(static_cast<Byte>((value >> 8) & 0xFF), static_cast<Byte>(value & 0xFF));
}
}
