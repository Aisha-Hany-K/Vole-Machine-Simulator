#pragma once
#include "Types.h"

namespace vole {
class RegisterFile {
public:
    static constexpr int COUNT = REGISTER_COUNT;
    Byte read(int index) const;
    void write(int index, Byte value);
    void reset();
    const std::array<Byte, COUNT>& all() const;
private:
    std::array<Byte, COUNT> regs_{};
};
}
