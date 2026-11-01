#include <iostream>
#include <bits/stdc++.h>
using namespace std;


// ==================================================
// 1. STATUS
// ==================================================

enum class Status
{
    NoProgram,
    Ready,
    Paused,
    Halted,
    Error
};


// ==================================================
// 2. SCREEN
// ==================================================

class Screen
{
private:
    vector<uint8_t> output;

public:
    void write(uint8_t value);
    void clear();
    string toHexString() const;
};


// ==================================================
// 3. MAIN MEMORY
// ==================================================

class MainMemory
{
private:
    array<uint8_t, 256> cells;
    Screen* screen;

public:
    MainMemory(Screen* screen);

    uint8_t read(int address) const;
    void write(int address, uint8_t value);
    void clear();

    const array<uint8_t, 256>& getCells() const;
};


// ==================================================
// 4. REGISTER FILE
// ==================================================

class RegisterFile
{
private:
    array<uint8_t, 16> registers;

public:
    RegisterFile();

    uint8_t read(int index) const;
    void write(int index, uint8_t value);
    void reset();

    const array<uint8_t, 16>& getAll() const;
};


// ==================================================
// 5. ALU
// ==================================================

class ALU
{
public:
    static uint8_t add(uint8_t a, uint8_t b);
    static uint8_t floatingAdd(uint8_t a, uint8_t b);

    static uint8_t bitwiseOR(uint8_t a, uint8_t b);
    static uint8_t bitwiseAND(uint8_t a, uint8_t b);
    static uint8_t bitwiseXOR(uint8_t a, uint8_t b);

    static uint8_t rotateRight(uint8_t value);
};


// ==================================================
// 6. CPU FORWARD DECLARATION
// ==================================================

class CPU;


// ==================================================
// 7. INSTRUCTION BASE CLASS
// ==================================================

class Instruction
{
protected:
    uint16_t word;

public:
    Instruction(uint16_t word);
    virtual ~Instruction() = default;

    virtual void execute(CPU& cpu) = 0;
    virtual string describe() const = 0;
};


// ==================================================
// 8. INDIVIDUAL INSTRUCTION CLASSES
// ==================================================

class LoadInstruction : public Instruction
{
public:
    LoadInstruction(uint16_t word);
    void execute(CPU& cpu) override;
    string describe() const override;
};


class LoadImmediateInstruction : public Instruction
{
public:
    LoadImmediateInstruction(uint16_t word);
    void execute(CPU& cpu) override;
    string describe() const override;
};


class StoreInstruction : public Instruction
{
public:
    StoreInstruction(uint16_t word);
    void execute(CPU& cpu) override;
    string describe() const override;
};


class MoveInstruction : public Instruction
{
public:
    MoveInstruction(uint16_t word);
    void execute(CPU& cpu) override;
    string describe() const override;
};


class AddInstruction : public Instruction
{
public:
    AddInstruction(uint16_t word);
    void execute(CPU& cpu) override;
    string describe() const override;
};


class FloatAddInstruction : public Instruction
{
public:
    FloatAddInstruction(uint16_t word);
    void execute(CPU& cpu) override;
    string describe() const override;
};


class OrInstruction : public Instruction
{
public:
    OrInstruction(uint16_t word);
    void execute(CPU& cpu) override;
    string describe() const override;
};


class AndInstruction : public Instruction
{
public:
    AndInstruction(uint16_t word);
    void execute(CPU& cpu) override;
    string describe() const override;
};


class XorInstruction : public Instruction
{
public:
    XorInstruction(uint16_t word);
    void execute(CPU& cpu) override;
    string describe() const override;
};


class RotateInstruction : public Instruction
{
public:
    RotateInstruction(uint16_t word);
    void execute(CPU& cpu) override;
    string describe() const override;
};


class JumpInstruction : public Instruction
{
public:
    JumpInstruction(uint16_t word);
    void execute(CPU& cpu) override;
    string describe() const override;
};


class HaltInstruction : public Instruction
{
public:
    HaltInstruction(uint16_t word);
    void execute(CPU& cpu) override;
    string describe() const override;
};


// ==================================================
// 9. INSTRUCTION DECODER
// ==================================================

class InstructionDecoder
{
public:
    static Instruction* decode(uint8_t high, uint8_t low);
    static Instruction* decodeHex(const string& hex);
};


// ==================================================
// 10. CPU
// ==================================================

class CPU
{
private:
    RegisterFile registerFile;
    MainMemory* memory;

    uint8_t pc;
    uint16_t ir;
    bool halted;

public:
    CPU(MainMemory* memory);

    void step();
    void jumpTo(uint8_t address);
    void halt();
    void reset();

    uint8_t getPC() const;
    uint16_t getIR() const;
    bool isHalted() const;

    RegisterFile& getRegisterFile();
    const RegisterFile& getRegisterFile() const;

    MainMemory* getMemory();
};


// ==================================================
// 11. PROGRAM LOADER
// ==================================================

class ProgramLoader
{
public:
    static bool loadFromFile(
        const string& filename,
        vector<uint8_t>& program
    );

    static bool validateStartAddress(int address);
    static bool validatePlacement(int startAddress, int programSize);

    static bool loadIntoMemory(
        MainMemory& memory,
        const vector<uint8_t>& program,
        int startAddress
    );
};


// ==================================================
// 12. SIMULATOR
// ==================================================

class Simulator
{
private:
    Screen screen;
    MainMemory memory;
    CPU cpu;

    Status status;
    string lastError;
    vector<uint8_t> loadedProgram;
    int startAddress;
    int maxSteps;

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
};


// ==================================================
// 13. CONSOLE GUI
// ==================================================

class ConsoleGUI
{
private:
    Simulator sim_;

    void doLoad();
    void doOverwrite();
    void askExitOrLoad();

public:
    void start();

    static void printState(const Simulator& simulator);
};


// ==================================================
// 14. MAIN
// ==================================================

int main()
{
    ConsoleGUI gui;
    gui.start();

    return 0;
}