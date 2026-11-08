#include "InstructionDecoder.h"
#include <cctype>
#include <stdexcept>
using namespace std;

Instruction* InstructionDecoder::decode(int high, int low) {
    int word = high * 256 + low;
    return makeInstruction(word);
}

Instruction* InstructionDecoder::decodeHex(string hex4) {
    if (hex4.size() != 4) {
        throw invalid_argument("Instruction " + hex4 + " must be 4 hex digits");
    }
    for (int i = 0; i < 4; i++) {
        if (!isxdigit(hex4[i])) {
            throw invalid_argument("Instruction " + hex4 + " has a character that is not hex");
        }
    }
    int word = stoi(hex4, nullptr, 16);
    return makeInstruction(word);
}

Instruction* InstructionDecoder::makeInstruction(int word) {
    int op = word / 4096;
    int second = (word / 256) % 16;
    int third = (word / 16) % 16;

    if (op == 1) return new LoadInstruction(word);
    if (op == 2) return new LoadImmediateInstruction(word);
    if (op == 3) return new StoreInstruction(word);
    if (op == 4) {
        if (second != 0) throw invalid_argument("Move instruction must be 40RS");
        return new MoveInstruction(word);
    }
    if (op == 5) return new AddInstruction(word);
    if (op == 6) return new FloatAddInstruction(word);
    if (op == 7) return new OrInstruction(word);
    if (op == 8) return new AndInstruction(word);
    if (op == 9) return new XorInstruction(word);
    if (op == 10) {
        if (third != 0) throw invalid_argument("Rotate instruction must be AR0X");
        return new RotateInstruction(word);
    }
    if (op == 11) return new JumpInstruction(word);
    if (op == 12) {
        if (word != 0xC000) throw invalid_argument("Halt instruction must be C000");
        return new HaltInstruction(word);
    }
    throw invalid_argument("Invalid opcode");
}