#pragma once
#include "Types.h"
#include "RegisterFile.h"
#include "MainMemory.h"

namespace vole {
class CPU {
public:
    explicit CPU(MainMemory& memory);
    void step();
    void jumpTo(int address);
    void halt();
    void reset(int startAddress);
    RegisterFile& registers();
    const RegisterFile& registers() const;
    MainMemory& memory();
    const MainMemory& memory() const;
    int pc() const;
    Word ir() const;
    bool halted() const;
private:
    RegisterFile registers_;
    MainMemory& memory_;
    int pc_ = 0;
    Word ir_ = 0;
    bool halted_ = false;
};
}
