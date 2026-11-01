#pragma once
#include "Types.h"

namespace vole {
class Screen {
public:
    static constexpr int ADDRESS = 0xFF;
    void write(Byte value);
    void clear();
    const std::vector<Byte>& output() const;
    std::string toHexString() const;
private:
    std::vector<Byte> output_;
};
}
