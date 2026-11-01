#pragma once
#include "Types.h"
#include "MainMemory.h"
#include <string>

namespace vole {
class ProgramLoader {
public:
    static std::vector<Byte> loadFromFile(const std::string& path);
    static void validateStartAddress(int start);
    static void validatePlacement(const std::vector<Byte>& program, int start);
    static void loadIntoMemory(const std::vector<Byte>& program, MainMemory& memory, int start);
private:
    static std::string trim(const std::string& text);
};
}
