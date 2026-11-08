#include "RegisterFile.h"
#include <iostream>

using namespace std;

RegisterFile::RegisterFile() : Reg(count, 0x00)
{
}

uint8_t RegisterFile::read(int index) const
{
    if (index >= 0 && index < static_cast<int>(count))
    {
        return Reg[index];
    }
    else
    {
        cout << "Error: Register index out of range (0-15)\n";
        return 0;
    }
}

void RegisterFile::write(int index, uint8_t value)
{
    if (index >= 0 && index < static_cast<int>(count))
    {
        Reg[index] = value;
    }
    else
    {
        cout << "Error: Register index out of range (0-15)\n";
    }
}

void RegisterFile::reset()
{
    for (size_t i = 0; i < count; ++i)
    {
        Reg[i] = 0x00;
    }
}

const vector<uint8_t>& RegisterFile::Get_all() const
{
    return Reg;
}







