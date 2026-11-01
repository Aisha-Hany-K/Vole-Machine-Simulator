#include "vole/Instruction.h"
#include "vole/CPU.h"
#include "vole/ALU.h"
#include <sstream>
#include <stdexcept>

namespace vole {
Instruction::Instruction(Word word) : word_(word) {}
int Instruction::opcode() const { return (word_ >> 12) & 0xF; }
int Instruction::r() const { return (word_ >> 8) & 0xF; }
int Instruction::s() const { return (word_ >> 4) & 0xF; }
int Instruction::t() const { return word_ & 0xF; }
int Instruction::xy() const { return word_ & 0xFF; }
Word Instruction::word() const { return word_; }

void LoadInstruction::execute(CPU& c) const { c.registers().write(r(), c.memory().read(xy())); }
std::string LoadInstruction::describe() const { return "LOAD R" + std::to_string(r()) + ", [" + hexByte(static_cast<Byte>(xy())) + "]"; }

void LoadImmediateInstruction::execute(CPU& c) const { c.registers().write(r(), static_cast<Byte>(xy())); }
std::string LoadImmediateInstruction::describe() const { return "LOADI R" + std::to_string(r()) + ", " + hexByte(static_cast<Byte>(xy())); }

void StoreInstruction::execute(CPU& c) const { c.memory().write(xy(), c.registers().read(r())); }
std::string StoreInstruction::describe() const { return "STORE R" + std::to_string(r()) + ", [" + hexByte(static_cast<Byte>(xy())) + "]"; }

void MoveInstruction::execute(CPU& c) const {
    if (s() != 0) throw std::runtime_error("Invalid MOVE instruction: second nibble must be 0.");
    c.registers().write(t(), c.registers().read(s()));
}
std::string MoveInstruction::describe() const { return "MOVE"; }

void AddInstruction::execute(CPU& c) const { c.registers().write(r(), ALU::addTwosComplement(c.registers().read(s()), c.registers().read(t()))); }
std::string AddInstruction::describe() const { return "ADD"; }

void FloatAddInstruction::execute(CPU& c) const { c.registers().write(r(), ALU::addFloatingPoint(c.registers().read(s()), c.registers().read(t()))); }
std::string FloatAddInstruction::describe() const { return "FLOAT ADD"; }

void OrInstruction::execute(CPU& c) const { c.registers().write(r(), ALU::bitwiseOr(c.registers().read(s()), c.registers().read(t()))); }
std::string OrInstruction::describe() const { return "OR"; }

void AndInstruction::execute(CPU& c) const { c.registers().write(r(), ALU::bitwiseAnd(c.registers().read(s()), c.registers().read(t()))); }
std::string AndInstruction::describe() const { return "AND"; }

void XorInstruction::execute(CPU& c) const { c.registers().write(r(), ALU::bitwiseXor(c.registers().read(s()), c.registers().read(t()))); }
std::string XorInstruction::describe() const { return "XOR"; }

void RotateInstruction::execute(CPU& c) const {
    if (s() != 0) throw std::runtime_error("Invalid ROTATE instruction: third nibble must be 0.");
    c.registers().write(r(), ALU::rotateRight(c.registers().read(r()), t()));
}
std::string RotateInstruction::describe() const { return "ROTATE"; }

void JumpInstruction::execute(CPU& c) const {
    if (c.registers().read(r()) == c.registers().read(0)) c.jumpTo(xy());
}
std::string JumpInstruction::describe() const { return "JUMP IF EQUAL"; }

void HaltInstruction::execute(CPU& c) const {
    if ((word_ & 0x0FFF) != 0) throw std::runtime_error("Invalid HALT instruction: expected C000.");
    c.halt();
}
std::string HaltInstruction::describe() const { return "HALT"; }
}
