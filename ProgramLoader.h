#ifndef PROGRAMLOADER_H
#define PROGRAMLOADER_H

#include <string>
#include <vector>
#include "MainMemory.h"
using namespace std;

class ProgramLoader {
public:
    static vector<int> loadFromFile(string path);
    static void validateStartAddress(int start);
    static void validatePlacement(vector<int> program, int start);
    static void loadIntoMemory(vector<int> program, MainMemory& memory, int start);

private:
    static string trim(string y);
};

#endif