#include "vole/Screen.h"
#include <sstream>

namespace vole {
void Screen::write(Byte value) { output_.push_back(value); }
void Screen::clear() { output_.clear(); }
const std::vector<Byte>& Screen::output() const { return output_; }
std::string Screen::toHexString() const {
    std::ostringstream out;
    for (std::size_t i = 0; i < output_.size(); ++i) {
        if (i) out << ' ';
        out << hexByte(output_[i]);
    }
    return out.str();
}
}
