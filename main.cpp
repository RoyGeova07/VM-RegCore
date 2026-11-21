#include<VM_REGCORE.h>
#include<iostream>
using namespace std;

int main()
{

    VM_RegCore vm;
    cout<<"VM-Regcore inicializado correctamente\n";
    cout<<"Registros: "<<vm.registros_contados()<<"\n";
    cout<<"PC: "<<vm.programa_contador()<<"\n";
    cout<<"Tamanio de la memoria: "<<vm.tamanio_memoria()<<" bytes\n";


    return 0;
}