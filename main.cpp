#include<VM_REGCORE.h>
#include<iostream>
using namespace std;

int main()
{

    VM_RegCore vm;
    auto resultado_carga=vm.load_binary("invalid.bin");
    if(!resultado_carga)
    {

        cout<<"Error al cargar el programa\n";
        return 1;

    }
    cout<<"Programa cargado correctamente\n";
    auto run_result=vm.run();
    if(!run_result)
    {

        cout<<"Error durante la ejecucion de la VM\n";
        return 1;

    }
    cout<<"Programa ejecutaco correctamente\n";
    cout<<"PC final: "<<vm.programa_contador()<<"\n";

    return 0;
}