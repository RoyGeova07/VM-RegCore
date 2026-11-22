#include<VM_REGCORE.h>
#include<iostream>
using namespace std;

int main()
{

    VM_RegCore vm;
    auto result=vm.load_binary("test.bin");
    if(!result)
    {

        cout<<"Error al cargar el archivo binario\n";
        return 1;

    }
    cout<<"Archivo binario cargado correctamente\n";
    cout<<"Tamanio de la memoria: "<<vm.tamanio_memoria()<<" bytes\n";
    cout<<"PC: "<<vm.programa_contador()<<"\n";
    // cout<<"VM-Regcore inicializado correctamente\n";
    // cout<<"Registros: "<<vm.registros_contados()<<"\n";
    // cout<<"PC: "<<vm.programa_contador()<<"\n";
    // cout<<"Tamanio de la memoria: "<<vm.tamanio_memoria()<<" bytes\n";
    // cout<<"Opcode ADD: "<<static_cast<int>(Opcode::ADD)<<"\n";
    // cout<<"Opcode LOAD_IM: "<<static_cast<int>(Opcode::LOAD_IM)<<"\n";
    // cout<<"Opcode MOV: "<<static_cast<int>(Opcode::MOV)<<"\n";
    // cout<<"Opcode SUB: "<<static_cast<int>(Opcode::SUB)<<"\n";
    // cout<<"Opcode JMP_IF: "<<static_cast<int>(Opcode::JMP_IF)<<"\n";
    // cout<<"Opcode PRINT: "<<static_cast<int>(Opcode::PRINT)<<"\n";
    // cout<<"Opcode HALT: "<<static_cast<int>(Opcode::HALT)<<"\n";



    return 0;
}