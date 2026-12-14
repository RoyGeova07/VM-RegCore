#include<VM_REGCORE.h>
#include<iostream>
using namespace std;

int main()
{

    VM_RegCore vm;
    auto resultado_carga=vm.load_binary("archivos_binarios/add.bin");
    if(!resultado_carga)
    {

        cout<<"Error al cargar el programa\n";
        cout<<"Codigo de error:"<<static_cast<int>(resultado_carga.error())<<"\n";
        return 1;

    }
    cout<<"Programa cargado correctamente\n";
    auto run_result=vm.run();
    if(!run_result)
    {

        cout<<"Error durante la ejecucion de la VM\n";
        cout<<"Codigo de error:"<<static_cast<int>(run_result.error())<<"\n";
        return 1;

    }
    cout<<"Programa ejecutado correctamente\n";

    auto r1=vm.leer_registros(1);
    auto r2=vm.leer_registros(2);
    auto r3=vm.leer_registros(3);
    auto r4=vm.leer_registros(4);
    auto r5=vm.leer_registros(5);
    if(!r1||!r2||!r3||!r4||!r5)
    {

        cout<<"Error al consultar los registros\n";
        return 1;

    }
    cout<<"R1: "<<*r1<<'\n';
    cout<<"R2: "<<*r2<<'\n';
    cout<<"R3: "<<*r3<<'\n';
    cout<<"R4: "<<*r4<<'\n';
    cout<<"R5: "<<*r5<<'\n';

    cout<<"PC final: "<<vm.programa_contador()<<'\n';

    return 0;
}