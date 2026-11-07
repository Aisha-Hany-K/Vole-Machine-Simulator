#include "ALU.header"
#include <cmath>
using namespace std;

Byte ALU::addTwosComplement(Byte a, Byte b) {
    int sum = a + b;
return static_cast<Byte>(sum);
}


double decodeFloat(Byte bits) {
    int sign = 1;

    if ((bits & 0x80) != 0) {
        sign = -1;
    }

    int exponentBits = (bits >> 4) & 0x07;
    int exponent = exponentBits - 4;

    int fractionBits = bits & 0x0F;
    double fraction = static_cast<double>(fractionBits) / 16.0;

    double powerOfTwo = pow(2.0, exponent);
    double value = sign * fraction * powerOfTwo;

    return value;
}

Byte encodeFloat(double value) {
    if (value == 0.0) {
        return 0;
    }

    const bool negative = value < 0.0;
    double magnitude = abs(value);
    int exponent = 0;

    while (magnitude >= 1.0 && exponent < 3) {
        magnitude = magnitude / 2.0;
        exponent = exponent + 1;
    }

    while (magnitude < 0.5 && exponent > -4) {
        magnitude = magnitude * 2.0;
        exponent = exponent - 1;
    }

    if (magnitude < 0.5) {
        return 0;
    }

    if (magnitude >= 1.0) {
        magnitude = 15.0 / 16.0;
        exponent = 3;
    }

    int fraction = round(static_cast<long double>(magnitude * 16.0));

    if (fraction > 15) {
        if (exponent < 3) {
            fraction = 8;
            exponent = exponent + 1;
        } else {
            fraction = 15;
        }
    }

    int signBits = 0;
    if (negative) {
        signBits = 0x80;
    }

    int biasedExponent = exponent + 4;
    int exponentBits = biasedExponent << 4;

    int encodedBits = signBits | exponentBits | fraction;

    return static_cast<Byte>(encodedBits);
}

Byte ALU::addFloatingPoint(Byte a, Byte b) { return encodeFloat(decodeFloat(a) + decodeFloat(b)); }
Byte ALU::bitwiseOr(Byte a, Byte b) { return static_cast<Byte>(a | b); }
Byte ALU::bitwiseAnd(Byte a, Byte b) { return static_cast<Byte>(a & b); }
Byte ALU::bitwiseXor(Byte a, Byte b) { return static_cast<Byte>(a ^ b); }
Byte ALU::rotateRight(Byte value, int count) {
    int shifts = count % 8;

    if (shifts < 0) {
        shifts += 8;
    }

    for (int i = 0; i < shifts; i++) {
        bool rightmostBit = (value & 1) != 0;

        value = value >> 1;

        if (rightmostBit) {
            value = value | 0x80;
        }
    }

    return value;
}
