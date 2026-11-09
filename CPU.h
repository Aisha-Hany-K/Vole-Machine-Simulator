#pragma once

#include "Types.h"
#include "RegisterFile.h"
#include "MainMemory.h"

class CPU {
private:
    RegisterFile registers_;
    MainMemory& memory_;
    int pc_ = 0;
    int ir_ = 0;
    bool halted_ = false;

public:
    explicit CPU(MainMemory& memory);

    void step();
    void jumpTo(int address);
    void halt();
    void reset(int startAddress);

    RegisterFile& registers();
    const RegisterFile& registers() const;
    MainMemory& memory();

    int pc() const;
    int ir() const;
    bool halted() const;
};