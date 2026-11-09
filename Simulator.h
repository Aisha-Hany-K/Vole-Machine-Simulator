#pragma once
#include "Status.h"
#include <string>
#include <vector>
#include <cstdint>
#include "Screen.h"
#include "MainMemory.h"
#include "CPU.h"
using namespace std;

class Simulator
{
private:
    Screen screen;
    MainMemory memory;
    CPU cpu;

    Status status = Status::NoProgram;
    string lastError = "";
    vector<int> loadedProgram;
    
    int startAddress = 0;
    int maxSteps = 1000;

public:
    Simulator();

    bool loadProgram(const string& filename, int startAddress);
    void setRegister(int index, uint8_t value);
    void setMemoryCell(int address, uint8_t value);

    void step();
    void run();
    void reset();

    Status getStatus() const;
    string getLastError() const;

    const Screen& getScreen() const;
    const MainMemory& getMemory() const;
    const CPU& getCPU() const;

    void setMaxSteps(int steps);

    ~Simulator();
};