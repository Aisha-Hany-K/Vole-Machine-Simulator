#pragma once
#include "Types.h"

namespace vole {
class ALU {
public:
    static Byte addTwosComplement(Byte a, Byte b);
    static Byte addFloatingPoint(Byte a, Byte b);
    static Byte bitwiseOr(Byte a, Byte b);
    static Byte bitwiseAnd(Byte a, Byte b);
    static Byte bitwiseXor(Byte a, Byte b);
    static Byte rotateRight(Byte value, int count);
};
}
