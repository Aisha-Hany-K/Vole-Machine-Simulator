#ifndef REGISTER_FILE_H
#define REGISTER_FILE_H
#include <vector>
#include <cstdint>
#include <cstddef>
using namespace std;
class RegisterFile
{
private:
    const size_t count = 16;
    vector<uint8_t> Reg;

public:
    RegisterFile();

    uint8_t read(int index) const;
    void write(int index, uint8_t value);
    void reset();
    const vector<uint8_t>& Get_all() const;
};

#endif 