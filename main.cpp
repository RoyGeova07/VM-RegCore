#include<VM_REGCORE.h>
#include<iostream>
using namespace std;

int main()
{

    VM_RegCore vm;
    auto resultado_carga=vm.load_binary("archivos_binarios/mov_invalid_source.bin");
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
    cout<<"Programa ejecutado correctamente\n";

    auto r1=vm.leer_registros(1);
    auto r2=vm.leer_registros(2);
    if(!r1|!r2)
    {

        cout<<"Error al consultar los registros\n";
        return 1;

    }
    cout<<"R1: "<<*r1<<'\n';
    cout<<"R15: "<<*r2<<'\n';

    cout<<"PC final: "<<vm.programa_contador()<<'\n';

    return 0;
}