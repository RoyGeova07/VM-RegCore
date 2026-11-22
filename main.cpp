#include<VM_REGCORE.h>
#include<iostream>
using namespace std;

int main()
{

    VM_RegCore vm;
    // auto result=vm.load_binary("test.bin");
    // if(!result)
    // {

    //     cout<<"Error al cargar el archivo binario\n";
    //     return 1;

    // }
    // cout<<"Archivo binario cargado correctamente\n";
    // auto byte1=vm.fetch();
    // auto byte2=vm.fetch();
    // auto byte3=vm.fetch();
    // if(!byte1||!byte2||!byte3)
    // {

    //     cout<<"Error durante el fetch\n";
    //     return 1;   

    // }
    // cout<<"Byte 1: "<<static_cast<int>(*byte1)<<"\n";
    // cout<<"Byte 2: "<<static_cast<int>(*byte2)<<"\n";
    // cout<<"Byte 3: "<<static_cast<int>(*byte3)<<"\n";

    // cout<<"PC actual: "<<vm.programa_contador()<<"\n";

    for(int i=0; i<8;++i)
    {
        auto result=vm.fetch();
        if(!result)
        {

            cout<<"Error inesperado durante Fetch\n";
            return 1;

        }

    }
    auto invalid_fetch=vm.fetch();
    if(!invalid_fetch)
    {

        cout<<"Fin de memoria detectado correctamente\n";

    }

    return 0;
}