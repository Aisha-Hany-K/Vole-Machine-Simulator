
#include<iostream>
#include<vector>
#include<cstdint>

using namespace std;

class Screen  
{
private:    
    vector <uint8_t> out_put;

public:
    void write (uint8_t value)
        {
            out_put.push_back(value);
        }
    void Clear ()
        {
            out_put.clear();
        }

};
