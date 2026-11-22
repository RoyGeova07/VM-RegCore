#include<VM_REGCORE.h>
#include<iostream>
using namespace std;

int main()
{

    VM_RegCore vm;
    uint8_t opcodes[]={1,2,3,4,5,6,255};
    for(uint8_t opcode:opcodes)
    {

        auto result=vm.decode(opcode);
        if(!result)
        {

            cout<<"Opcode invalido: "<<static_cast<int>(opcode)<<"\n";
            return 1;

        }
        cout<<"Opcode "<<static_cast<int>(opcode)<<" reconocido correctamente\n";

        
    }
    auto invalido=vm.decode(99);
    if(!invalido)
    {

        cout<<"Opcode 99 rechazado correctamente\n";

    }

    return 0;
}