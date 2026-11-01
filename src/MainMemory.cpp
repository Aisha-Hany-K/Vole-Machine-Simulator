#include "vole/MainMemory.h"
#include <stdexcept>

namespace vole {
MainMemory::MainMemory(Screen& screen) : screen_(screen) {}
Byte MainMemory::read(int address) const {
    if (address < 0 || address >= SIZE) throw std::out_of_range("Memory address must be 00..FF.");
    return cells_[address];
}
void MainMemory::write(int address, Byte value) {
    if (address < 0 || address >= SIZE) throw std::out_of_range("Memory address must be 00..FF.");
    cells_[address] = value;
    if (address == Screen::ADDRESS) screen_.write(value);
}
void MainMemory::clear() { cells_.fill(0); }
const std::array<Byte, SIZE>& MainMemory::cells() const { return cells_; }
}
