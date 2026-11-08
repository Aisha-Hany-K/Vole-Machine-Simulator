#ifndef _MAIN_MEMORY_CLASS_H
#define _MAIN_MEMORY_CLASS_H
#include <iostream>
#include <vector>
#include <cstdint>
#include"Screen_Class.cpp"
using namespace std;
class Main_Memory
{
    private:
        const int size = 256;
        vector<uint8_t> memory;
    public:
        Main_Memory(): memory(size,0){}

        uint8_t read (uint8_t addres)
        {
            return (memory[addres]);
        }

};
#endif