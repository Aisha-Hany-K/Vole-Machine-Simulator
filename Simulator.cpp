#include "Simulator.h"
#include "ProgramLoader.h"
#include "RegisterFile.h"
#include <stdexcept>

Simulator::Simulator(): screen(),memory(screen),cpu(memory){}

bool Simulator::loadProgram(const string& filename, int startAddress)
{
    try
    {
        vector<int> instructions;
        lastError = "";

        instructions = ProgramLoader::loadFromFile(filename);
        ProgramLoader::validateStartAddress(startAddress);
        ProgramLoader::validatePlacement(instructions, startAddress);
        ProgramLoader::loadIntoMemory(instructions, memory,startAddress);

        status = Status::Ready;
        cpu.reset(startAddress);
        this->loadedProgram = instructions;
        this->startAddress = startAddress;
        return true;
    }
    catch(const std::exception& e)
    {
        status = Status::Error;
        lastError = e.what();

        return false;
    }
    
}
void Simulator::setRegister(int index, uint8_t value)
{
    cpu.registers().write(index, value);
}
void Simulator::setMemoryCell(int address, uint8_t value)
{
    memory.write(address, value);
}

void Simulator::step()
{
    try
    {
        if(status != Status::Ready && status != Status::Paused)
        {
            return;
        }

        lastError = "";

        cpu.step();
        if(cpu.halted())
        {
            status = Status::Halted;
            return;
        }

        status = Status::Paused;
    }
    catch(const std::exception& e)
    {
        status = Status::Error;
        lastError = e.what();
    }
    
    
}
void Simulator::run()
{
    try
    {
        if(status != Status::Ready && status != Status::Paused)
        {
            return;
        }
        int x =0;
        while(!cpu.halted() && x < maxSteps)
        {
            cpu.step();
            x++;
        }
        if(cpu.halted())
        {
            status = Status::Halted;
        }
        else
        {
            status = Status::Paused;
        }
    }
    catch(const std::exception& e)
    {
        status = Status::Error;
        lastError = e.what();
    }
    
    
}
void Simulator::reset()
{
    cpu.reset(startAddress);
    screen.Clear();
    lastError = "";
    if(loadedProgram.empty())
    {
        status = Status::NoProgram;
    }
    else
    {
        status = Status::Ready;
    }
}

Status Simulator::getStatus() const
{
    return status;
}
string Simulator::getLastError() const
{
    return lastError;
}

const Screen& Simulator::getScreen() const
{
    return screen;
}
const MainMemory& Simulator::getMemory() const
{
    return memory;
}
const CPU& Simulator::getCPU() const
{
    return cpu;
}

void Simulator::setMaxSteps(int steps)
{
    try
    {
        if(steps <= 0)
        {
            throw runtime_error("Max steps must be greater than zero");
        }

        maxSteps = steps;
    }
    catch(const std::exception& e)
    {
        status = Status::Error;
        lastError = e.what();
    }
    
}

Simulator::~Simulator() = default;