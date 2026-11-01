#include "vole/ALU.h"

namespace vole {
Byte ALU::addTwosComplement(Byte a, Byte b) { return static_cast<Byte>(a + b); }
Byte ALU::addFloatingPoint(Byte a, Byte b) {
    // TODO: Implement using the exact floating-point format specified by your course.
    // Do not assume an encoding until the team confirms it with the assignment/TA.
    (void)a; (void)b;
    return 0;
}
Byte ALU::bitwiseOr(Byte a, Byte b) { return static_cast<Byte>(a | b); }
Byte ALU::bitwiseAnd(Byte a, Byte b) { return static_cast<Byte>(a & b); }
Byte ALU::bitwiseXor(Byte a, Byte b) { return static_cast<Byte>(a ^ b); }
Byte ALU::rotateRight(Byte value, int count) {
    count %= 8;
    return static_cast<Byte>((value >> count) | (value << ((8 - count) % 8)));
}
}
