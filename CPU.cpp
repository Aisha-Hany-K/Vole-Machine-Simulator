#include "CPU.h"
#include "InstructionDecoder.h"
#include <stdexcept>

CPU::CPU(MainMemory& memory)
    : memory_(memory) {
}

void CPU::step() {
    if (halted_) {
        return;
    }

    bool pcIsInvalid = pc_ < 0 || pc_ > 0xFE || pc_ % 2 != 0;

    if (pcIsInvalid) {
        throw runtime_error("Invalid program counter: address must be even and between 00 and FE");
    }

    Byte high = memory_.read(pc_);
    Byte low = memory_.read(pc_ + 1);

    ir_ = high * 256 + low;
    pc_ = pc_ + 2;

    auto instruction = InstructionDecoder::decode(high, low);
    instruction->execute(*this);
}

void CPU::jumpTo(int address) {
    pc_ = address;
}

void CPU::halt() {
    halted_ = true;
}

void CPU::reset(int startAddress) {
    pc_ = startAddress;
    ir_ = 0;
    halted_ = false;
    registers_.reset();
}

RegisterFile& CPU::registers() {
    return registers_;
}

MainMemory& CPU::memory() {
    return memory_;
}

int CPU::pc() const {
    return pc_;
}

int CPU::ir() const {
    return ir_;
}

bool CPU::halted() const {
    return halted_;
}

const RegisterFile& CPU::registers() const
{
    return registers_;
}