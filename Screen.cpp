#include "Screen.h"
#include <sstream>
#include <iomanip>

using namespace std;

void Screen::write(uint8_t value) 
{
    out_put.push_back(value);
}

void Screen::Clear() 
{
    out_put.clear();
}

string Screen::toHexString() const 
{
    ostringstream ss;
    for (size_t i = 0; i < out_put.size(); ++i)
    {
        ss << hex 
           << uppercase 
           << setw(2) 
           << setfill('0') 
           << static_cast<int>(out_put[i]);

        if (i + 1 < out_put.size()) 
        {
            ss << " ";
        }
    }
    return ss.str();
}

const vector<uint8_t>& Screen::get_output() const
{
    return out_put;
}
