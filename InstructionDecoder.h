#ifndef INSTRUCTIONDECODER_H
#define INSTRUCTIONDECODER_H

#include <string>
#include "Instruction.h"
using namespace std;

class InstructionDecoder {
public:
    static Instruction* decode(int high, int low);
    static Instruction* decodeHex(string hex4);

private:
    static Instruction* makeInstruction(int word);
};

#endif