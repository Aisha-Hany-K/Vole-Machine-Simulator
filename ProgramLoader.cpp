#include "ProgramLoader.h"
#include "InstructionDecoder.h"
#include <fstream>
#include <cctype>
#include <stdexcept>
using namespace std;

string ProgramLoader::trim(string y) {
    int start = 0;
    while (start < (int)y.size() && isspace(y[start])) start++;
    int end = (int)y.size() - 1;
    while (end >= start && isspace(y[end])) end--;
    return y.substr(start, end - start + 1);
}

vector<int> ProgramLoader::loadFromFile(string path) {
    ifstream file(path);
    if (!file.is_open()) {
        throw runtime_error("Cannot open file " + path);
    }

    vector<int> program;
    string line;
    int lineNumber = 0;

    while (getline(file, line)) {
        lineNumber++;
        line = trim(line);
        if (line == "" || line[0] == ';') continue;

        string text = line.substr(0, 4);
        try {
            Instruction* ins = InstructionDecoder::decodeHex(text);
            program.push_back(ins->word());
            delete ins;
        } catch (invalid_argument& j) {
            throw runtime_error("Line " + to_string(lineNumber) + ": " + j.what());
        }
    }

    if (program.size() == 0) {
        throw runtime_error("The file has no instructions");
    }
    return program;
}

void ProgramLoader::validateStartAddress(int start) {
    if (start < 0 || start > 0xFE) {
        throw invalid_argument("Start address must be between 00 and FE");
    }
    if (start % 2 != 0) {
        throw invalid_argument("Start address must be even");
    }
}

void ProgramLoader::validatePlacement(vector<int> program, int start) {
    if (start + program.size() * 2 > 0xFF) {
        throw invalid_argument("Program is too big, it must end before cell FF");
    }
}

void ProgramLoader::loadIntoMemory(vector<int> program, MainMemory& memory, int start) {
    validateStartAddress(start);
    validatePlacement(program, start);

    int address = start;
    for (int q = 0; q < (int)program.size(); q++) {
        memory.write(address, program[q] / 256);
        memory.write(address + 1, program[q] % 256);
        address += 2;
    }
}