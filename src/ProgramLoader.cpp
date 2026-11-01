#include "vole/ProgramLoader.h"
#include "vole/InstructionDecoder.h"
#include <fstream>
#include <sstream>
#include <algorithm>
#include <cctype>
#include <stdexcept>

namespace vole {
std::string ProgramLoader::trim(const std::string& s) {
    auto first = std::find_if_not(s.begin(), s.end(), [](unsigned char c){ return std::isspace(c); });
    auto last = std::find_if_not(s.rbegin(), s.rend(), [](unsigned char c){ return std::isspace(c); }).base();
    return (first < last) ? std::string(first, last) : std::string();
}
std::vector<Byte> ProgramLoader::loadFromFile(const std::string& path) {
    std::ifstream file(path);
    if (!file) throw std::runtime_error("Could not open program file.");
    std::vector<Byte> bytes;
    std::string line;
    int lineNumber = 0;
    while (std::getline(file, line)) {
        ++lineNumber;
        line = trim(line);
        if (line.empty() || line[0] == ';') continue;
        if (line.size() < 4) throw std::runtime_error("Invalid instruction at line " + std::to_string(lineNumber));
        std::string word = line.substr(0, 4);
        try { (void)InstructionDecoder::decodeHex(word); }
        catch (const std::exception& e) {
            throw std::runtime_error("Invalid instruction at line " + std::to_string(lineNumber) + ": " + e.what());
        }
        unsigned int value = static_cast<unsigned int>(std::stoul(word, nullptr, 16));
        bytes.push_back(static_cast<Byte>((value >> 8) & 0xFF));
        bytes.push_back(static_cast<Byte>(value & 0xFF));
    }
    if (bytes.empty()) throw std::runtime_error("The program is empty.");
    return bytes;
}
void ProgramLoader::validateStartAddress(int start) {
    if (start < 0 || start > 0xFE) throw std::runtime_error("Start address must be between 00 and FE.");
    if (start % 2 != 0) throw std::runtime_error("Start address must be even.");
}
void ProgramLoader::validatePlacement(const std::vector<Byte>& program, int start) {
    validateStartAddress(start);
    if (start + static_cast<int>(program.size()) > 0xFF)
        throw std::runtime_error("Program does not fit before screen address FF.");
}
void ProgramLoader::loadIntoMemory(const std::vector<Byte>& program, MainMemory& memory, int start) {
    validatePlacement(program, start);
    for (std::size_t i = 0; i < program.size(); ++i)
        memory.write(start + static_cast<int>(i), program[i]);
}
}
