#include "Instruction.header"
#include "CPU.h"
#include "ALU.h"
#include <iomanip>
#include <sstream>

using namespace std;

Instruction::Instruction(int word) {
    word_ = word & 0xFFFF;
}

int Instruction::opcode() const {
    return (word_ >> 12) & 0xF;
}

int Instruction::r() const {
    return (word_ >> 8) & 0xF;
}

int Instruction::s() const {
    return (word_ >> 4) & 0xF;
}

int Instruction::t() const {
    return word_ & 0xF;
}

int Instruction::xy() const {
    return word_ & 0xFF;
}

int Instruction::word() const {
    return word_;
}

string Instruction::describe() const {
    ostringstream out;

    out << uppercase
        << hex
        << setfill('0')
        << setw(4)
        << word_;

    return out.str();
}

void LoadInstruction::execute(CPU& cpu) const {
    Byte value = cpu.memory().read(xy());
    cpu.registers().write(r(), value);
}

string LoadInstruction::describe() const {
    return "LOAD R" + to_string(r()) + ", [" +
           to_string(xy()) + "]";
}

void LoadImmediateInstruction::execute(CPU& cpu) const {
    Byte value = static_cast<Byte>(xy());
    cpu.registers().write(r(), value);
}

string LoadImmediateInstruction::describe() const {
    return "LOAD R" + to_string(r()) + ", #" +
           to_string(xy());
}

void StoreInstruction::execute(CPU& cpu) const {
    Byte value = cpu.registers().read(r());
    cpu.memory().write(xy(), value);
}

string StoreInstruction::describe() const {
    return "STORE R" + to_string(r()) + ", [" +
           to_string(xy()) + "]";
}

void MoveInstruction::execute(CPU& cpu) const {
    Byte value = cpu.registers().read(s());
    cpu.registers().write(t(), value);
}

string MoveInstruction::describe() const {
    return "MOVE R" + to_string(s()) + ", R" +
           to_string(t());
}

void AddInstruction::execute(CPU& cpu) const {
    Byte firstValue = cpu.registers().read(s());
    Byte secondValue = cpu.registers().read(t());
    Byte result = ALU::addTwosComplement(firstValue, secondValue);

    cpu.registers().write(r(), result);
}

string AddInstruction::describe() const {
    return "ADD R" + to_string(r()) + ", R" +
           to_string(s()) + ", R" + to_string(t());
}

void FloatAddInstruction::execute(CPU& cpu) const {
    Byte firstValue = cpu.registers().read(s());
    Byte secondValue = cpu.registers().read(t());
    Byte result = ALU::addFloatingPoint(firstValue, secondValue);

    cpu.registers().write(r(), result);
}

string FloatAddInstruction::describe() const {
    return "FLOAT_ADD R" + to_string(r()) + ", R" +
           to_string(s()) + ", R" + to_string(t());
}

void OrInstruction::execute(CPU& cpu) const {
    Byte firstValue = cpu.registers().read(s());
    Byte secondValue = cpu.registers().read(t());
    Byte result = ALU::bitwiseOr(firstValue, secondValue);

    cpu.registers().write(r(), result);
}

string OrInstruction::describe() const {
    return "OR R" + to_string(r()) + ", R" +
           to_string(s()) + ", R" + to_string(t());
}

void AndInstruction::execute(CPU& cpu) const {
    Byte firstValue = cpu.registers().read(s());
    Byte secondValue = cpu.registers().read(t());
    Byte result = ALU::bitwiseAnd(firstValue, secondValue);

    cpu.registers().write(r(), result);
}

string AndInstruction::describe() const {
    return "AND R" + to_string(r()) + ", R" +
           to_string(s()) + ", R" + to_string(t());
}

void XorInstruction::execute(CPU& cpu) const {
    Byte firstValue = cpu.registers().read(s());
    Byte secondValue = cpu.registers().read(t());
    Byte result = ALU::bitwiseXor(firstValue, secondValue);

    cpu.registers().write(r(), result);
}

string XorInstruction::describe() const {
    return "XOR R" + to_string(r()) + ", R" +
           to_string(s()) + ", R" + to_string(t());
}

void RotateInstruction::execute(CPU& cpu) const {
    Byte value = cpu.registers().read(r());
    Byte result = ALU::rotateRight(value, t());

    cpu.registers().write(r(), result);
}

string RotateInstruction::describe() const {
    return "ROTATE R" + to_string(r()) + ", " +
           to_string(t());
}

void JumpInstruction::execute(CPU& cpu) const {
    Byte registerValue = cpu.registers().read(r());
    Byte zeroRegisterValue = cpu.registers().read(0);

    if (registerValue == zeroRegisterValue) {
        cpu.jumpTo(xy());
    }
}

string JumpInstruction::describe() const {
    return "JUMP R" + to_string(r()) + ", " +
           to_string(xy());
}

void HaltInstruction::execute(CPU& cpu) const {
    cpu.halt();
}

string HaltInstruction::describe() const {
    return "HALT";
}