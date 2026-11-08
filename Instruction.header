#pragma once

#include "Types.h"
#include <string>

using namespace std;

class CPU;

class Instruction {
protected:
    int word_;

public:
    explicit Instruction(int word);
    virtual ~Instruction() = default;

    virtual void execute(CPU& cpu) const = 0;
    virtual string describe() const;

    int opcode() const;
    int r() const;
    int s() const;
    int t() const;
    int xy() const;
    int word() const;
};

class LoadInstruction final : public Instruction {
public:
    using Instruction::Instruction;

    void execute(CPU& cpu) const override;
    string describe() const override;
};

class LoadImmediateInstruction final : public Instruction {
public:
    using Instruction::Instruction;

    void execute(CPU& cpu) const override;
    string describe() const override;
};

class StoreInstruction final : public Instruction {
public:
    using Instruction::Instruction;

    void execute(CPU& cpu) const override;
    string describe() const override;
};

class MoveInstruction final : public Instruction {
public:
    using Instruction::Instruction;

    void execute(CPU& cpu) const override;
    string describe() const override;
};

class AddInstruction final : public Instruction {
public:
    using Instruction::Instruction;

    void execute(CPU& cpu) const override;
    string describe() const override;
};

class FloatAddInstruction final : public Instruction {
public:
    using Instruction::Instruction;

    void execute(CPU& cpu) const override;
    string describe() const override;
};

class OrInstruction final : public Instruction {
public:
    using Instruction::Instruction;

    void execute(CPU& cpu) const override;
    string describe() const override;
};

class AndInstruction final : public Instruction {
public:
    using Instruction::Instruction;

    void execute(CPU& cpu) const override;
    string describe() const override;
};

class XorInstruction final : public Instruction {
public:
    using Instruction::Instruction;

    void execute(CPU& cpu) const override;
    string describe() const override;
};

class RotateInstruction final : public Instruction {
public:
    using Instruction::Instruction;

    void execute(CPU& cpu) const override;
    string describe() const override;
};

class JumpInstruction final : public Instruction {
public:
    using Instruction::Instruction;

    void execute(CPU& cpu) const override;
    string describe() const override;
};

class HaltInstruction final : public Instruction {
public:
    using Instruction::Instruction;

    void execute(CPU& cpu) const override;
    string describe() const override;
};