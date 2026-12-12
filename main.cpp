#include<VM_REGCORE.h>
#include<iostream>
using namespace std;

int main()
{

    VM_RegCore vm;
    auto resultado_carga=vm.load_binary("archivos_binarios/jmp_if_backward_out.bin");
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
    if(!r1||!r2||!r3)
    {

        cout<<"Error al consultar los registros\n";
        return 1;

    }
    cout<<"R1: "<<*r1<<'\n';
    cout<<"R2: "<<*r2<<'\n';
    cout<<"R3: "<<*r3<<'\n';

    cout<<"PC final: "<<vm.programa_contador()<<'\n';

    return 0;
}