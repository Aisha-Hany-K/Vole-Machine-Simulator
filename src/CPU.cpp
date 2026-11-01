#include "vole/CPU.h"
#include "vole/InstructionDecoder.h"
#include <stdexcept>

namespace vole {
CPU::CPU(MainMemory& memory) : memory_(memory) {}
void CPU::step() {
    if (halted_) return;
    if (pc_ < 0 || pc_ > 0xFE || (pc_ % 2 != 0))
        throw std::runtime_error("PC must be even and within 00..FE before instruction fetch.");
    Byte high = memory_.read(pc_);
    Byte low = memory_.read(pc_ + 1);
    ir_ = static_cast<Word>((high << 8) | low);
    pc_ += 2;
    auto instruction = InstructionDecoder::decode(high, low);
    instruction->execute(*this);
}
void CPU::jumpTo(int address) { pc_ = address; }
void CPU::halt() { halted_ = true; }
void CPU::reset(int startAddress) {
    registers_.reset(); pc_ = startAddress; ir_ = 0; halted_ = false;
}
RegisterFile& CPU::registers() { return registers_; }
const RegisterFile& CPU::registers() const { return registers_; }
MainMemory& CPU::memory() { return memory_; }
const MainMemory& CPU::memory() const { return memory_; }
int CPU::pc() const { return pc_; }
Word CPU::ir() const { return ir_; }
bool CPU::halted() const { return halted_; }
}
