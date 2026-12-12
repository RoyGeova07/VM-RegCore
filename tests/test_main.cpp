#include"VM_REGCORE.h"
#include<algorithm>
#include<filesystem>
#include<iostream>
#include<limits>
#include<vector>

using namespace std;
namespace fs=std::filesystem;

#ifndef RUTA_BINARIOS
#define RUTA_BINARIOS "archivos_binarios"
#endif

//ruta de archivos binarios se difine en el cmake
const fs::path carpetita=RUTA_BINARIOS;
const char*archivo_main="jmp_if_backward_out.bin";
const char* nombre_error(VMError error)
{
    switch (error)
    {
        case VMError::INVALID_OPCODE: return "INVALID_OPCODE";
        case VMError::REG_OUT_OF_BOUNDS: return "REG_OUT_OF_BOUNDS";
        case VMError::DIVISION_BY_ZERO: return "DIVISION_BY_ZERO";
        case VMError::TYPE_MISMATCH: return "TYPE_MISMATCH";
        case VMError::FILE_NOT_FOUND: return "FILE_NOT_FOUND";
        case VMError::ERROR_LECTURA_ARCHIVO: return "ERROR_LECTURA_ARCHIVO";
        case VMError::CONTADOR_PROGRAMA_FUERA_DE_LIMITES: return "CONTADOR_PROGRAMA_FUERA_DE_LIMITES";
        case VMError::INSTRUCCION_NO_IMPLEMENTADA: return "INSTRUCCION_NO_IMPLEMENTADA";
    }
    return "ERROR_DESCONOCIDO";
}

bool ejecutar_archivo(const fs::path& ruta)
{

    cout<<"\n=== "<<ruta.filename().string()<<" ===\n";
    VM_RegCore vm;
    auto resultado=vm.load_binary(ruta.string());
    if(resultado)
    {

        resultado=vm.run();

    }
    if(!resultado)
    {

        cout<<"Error: "<<nombre_error(resultado.error())<<" (codigo) "<<static_cast<int>(resultado.error())<<" )\n";
        return false;

    }
    cout<<"OK. PC final: "<<vm.programa_contador()<<"\n";
    return true;

}

void ejecutar_todos()
{

    if(!fs::is_directory(carpetita))
    {

        cout<<"No se encontro la carpeta: "<<carpetita.string()<<"\n";
        return;

    }
    vector<fs::path>archivos;
    for(const auto& entrada : fs::directory_iterator(carpetita))
    {

        if(entrada.is_regular_file()&&entrada.path().extension()==".bin"){
            archivos.push_back(entrada.path());
        }

    }
    sort(archivos.begin(),archivos.end());
    int correctos=0;
    for(const auto& archivo:archivos){
        if(ejecutar_archivo(archivo)){
            ++correctos;
        }
    }
    cout<<"\nTotal: "<<archivos.size()<<" | sin errores: "<<correctos<<" | con error: "<<archivos.size()-correctos<<"\n";


}

int main()
{

    int opc=0;
    while (opc!=3)
    {

        cout<<"\n --- MENU VM-RegCore ----\n"
        <<"1. Ejecutar todos los archivos binarios\n"
        <<"2. Ejecutar el archivo del main ("<<archivo_main<<" )\n"
        <<"3. Salir\n"
        <<"Opcion: ";

        if(!(cin>>opc)){

            if(cin.eof()){
                break;
            }

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(),'\n');
            opc=0;
        }
        

        switch (opc)
        {
       
            case 1:ejecutar_todos();break;
            case 2:ejecutar_archivo(carpetita/archivo_main);break;
            case 3: cout<<"Saliendo...\n";break;
            default:cout<<"Opcion no valida\n";break;
    
        }
    }
    
    return 0;//>:(
}