#pragma once
#include "Types.h"
#include "Screen.h"

namespace vole {
class MainMemory {
public:
    static constexpr int SIZE = MEMORY_SIZE;
    explicit MainMemory(Screen& screen);
    Byte read(int address) const;
    void write(int address, Byte value);
    void clear();
    const std::array<Byte, SIZE>& cells() const;
private:
    std::array<Byte, SIZE> cells_{};
    Screen& screen_;
};
}
