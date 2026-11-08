#ifndef MAIN_MEMORY_H
#define MAIN_MEMORY_H

#include <vector>
#include <cstdint>
#include <cstddef>
#include "Screen.h"

using namespace std;

class MainMemory
{
private:
    const size_t size = 256;
    vector<uint8_t> memory;
    Screen& scr;

public:
    explicit MainMemory(Screen& screen);

    uint8_t read(size_t address) const;
    void write(size_t address, uint8_t value);
    void clear();
    const vector<uint8_t>& get_memory() const;
};

#endif 
