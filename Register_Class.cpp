
#include <iostream>
#include <vector>
#include <cstdint>
using namespace std;
class Register_Class
{
private:
    const int count=16;
    vector<uint8_t> Reg;
public :
    Register_Class():   Reg(count,0){}
   
    uint8_t read(int index)
    {
        if (index <=15 && index >=0)
        {
            return Reg[index];
        }
         else 
        { 
        cout << "the index is out of range 0-15\n";
        }
    }
    void write(int index , uint8_t value)
    {
        if (index <=15 && index >=0)
        {
            Reg[index] =value ;
        }
         else 
        { 
        cout << "the index is out of range 0-15\n";
        }
    }
    void reset()
    {
        for (int i=0; i<count; i++)
        {
            Reg[i]=0;
        }

    }
   const vector< uint8_t> Get_all() 
    {
        return Reg;

    }
};








