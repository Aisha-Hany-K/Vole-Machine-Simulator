#pragma once
#include "Types.h"
#include "Screen.h"
#include "MainMemory.h"
#include "CPU.h"
#include <string>

namespace vole {
enum class Status { NoProgram, Ready, Paused, Halted, Error };

class Simulator {
public:
    Simulator();
    void loadProgram(const std::string& path, int startAddress);
    void setRegister(int index, int value);
    void setMemoryCell(int address, int value);
    Status step();
    Status run();
    void reset();
    Status status() const;
    std::string lastError() const;
    int pc() const;
    Word ir() const;
    const std::array<Byte, REGISTER_COUNT>& registers() const;
    const std::array<Byte, MEMORY_SIZE>& memory() const;
    std::string screenOutput() const;
    void setMaxSteps(int n);
private:
    Screen screen_;
    MainMemory memory_;
    CPU cpu_;
    Status status_ = Status::NoProgram;
    std::string lastError_;
    std::vector<Byte> loaded_;
    int start_ = 0;
    int maxSteps_ = 10000;
};
}
