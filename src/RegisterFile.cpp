#include "vole/RegisterFile.h"
#include <stdexcept>

namespace vole {
Byte RegisterFile::read(int index) const {
    if (index < 0 || index >= COUNT) throw std::out_of_range("Register index must be 0..15.");
    return regs_[index];
}
void RegisterFile::write(int index, Byte value) {
    if (index < 0 || index >= COUNT) throw std::out_of_range("Register index must be 0..15.");
    regs_[index] = value;
}
void RegisterFile::reset() { regs_.fill(0); }
const std::array<Byte, RegisterFile::COUNT>& RegisterFile::all() const { return regs_; }
}
