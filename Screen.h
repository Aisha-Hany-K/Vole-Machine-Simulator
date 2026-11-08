#ifndef SCREEN_H
#define SCREEN_H

#include <vector>
#include <cstdint>
#include <string>

using namespace std;

class Screen 
{
private:
    vector<uint8_t> out_put;

public:
    Screen() = default;

    void write(uint8_t value);
    void Clear();
    string toHexString() const;
    const vector<uint8_t>& get_output() const;
};

#endif 