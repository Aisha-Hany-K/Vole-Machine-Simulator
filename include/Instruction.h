#pragma once
#include "Types.h"
#include <memory>

namespace vole {
class CPU;

class Instruction {
public:
    explicit Instruction(Word word);
    virtual ~Instruction() = default;
    virtual void execute(CPU& cpu) const = 0;
    virtual std::string describe() const = 0;

    int opcode() const;
    int r() const;
    int s() const;
    int t() const;
    int xy() const;
    Word word() const;
protected:
    Word word_;
};

#define DECLARE_INSTRUCTION(ClassName) \
class ClassName : public Instruction { \
public: \
    using Instruction::Instruction; \
    void execute(CPU& cpu) const override; \
    std::string describe() const override; \
};

DECLARE_INSTRUCTION(LoadInstruction)
DECLARE_INSTRUCTION(LoadImmediateInstruction)
DECLARE_INSTRUCTION(StoreInstruction)
DECLARE_INSTRUCTION(MoveInstruction)
DECLARE_INSTRUCTION(AddInstruction)
DECLARE_INSTRUCTION(FloatAddInstruction)
DECLARE_INSTRUCTION(OrInstruction)
DECLARE_INSTRUCTION(AndInstruction)
DECLARE_INSTRUCTION(XorInstruction)
DECLARE_INSTRUCTION(RotateInstruction)
DECLARE_INSTRUCTION(JumpInstruction)
DECLARE_INSTRUCTION(HaltInstruction)

#undef DECLARE_INSTRUCTION
}
