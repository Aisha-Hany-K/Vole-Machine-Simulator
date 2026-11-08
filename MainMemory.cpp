#include "MainMemory.h"
#include <iostream>
using namespace std;

MainMemory::MainMemory(Screen& screen) 
    : memory(size, 0x00), scr(screen)
{
}

uint8_t MainMemory::read(size_t address) const
{
    if (address < size)
    {
        return memory[address];
    }
    else
    {
        cout << "Error: Memory read address out of range (0-255)\n";
        return 0;
    }
}

void MainMemory::write(size_t address, uint8_t value)
{
    if (address < size)
    {
        memory[address] = value;

        if (address == 0xFF)
        {
            scr.write(value);
        }
    }
    else
    {
        cout << "Error: Memory write address out of range (0-255)\n";
    }
}

void MainMemory::clear()
{
    for (size_t i = 0; i < size; ++i)
    {
        memory[i] = 0x00;
    }
}

const vector<uint8_t>& MainMemory::get_memory() const
{
    return memory;
}