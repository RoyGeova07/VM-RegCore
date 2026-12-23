#define DOCTEST_CONFIG_IMPLEMENT
#include"VM_REGCORE.h"
#include"doctest.h"
#include<filesystem>
#include<fstream>
#include<iostream>
#include<limits>
#include<sstream>
#include<string>
#include<vector>

using std::cin;
using std::cout;
using std::numeric_limits;
using std::ofstream;
using std::ostringstream;
using std::size_t;
using std::streamsize;
using std::string;
using std::uint8_t;
using std::vector;
using std::expected;
using std::ios;

namespace fs=std::filesystem;

#ifndef RUTA_BINARIOS
#define RUTA_BINARIOS "archivos_binarios"
#endif

//ruta de archivos binarios se difine en el cmake
const fs::path carpetita=RUTA_BINARIOS;
const char*archivo_main="add.bin";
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

void mostrar_error(VMError error){

    cout<<" Error: "<<nombre_error(error)<<" (codigo "<<static_cast<int>(error)<<")\n";

}

//aqui solo se mostraran R1,R2 Y R3
void mostrar_registros(const VM_RegCore& vm){

    cout<<" Exito ->";
    for(size_t recorrido=1;recorrido<=3;recorrido++){

        auto valor=vm.leer_registros(recorrido);
        if(valor)
            cout<<" R"<<recorrido<<"="<<*valor;

    }
    cout<<"\n";
    //PC final = byte donde quedo el programa. Cada instruccion mide 4 bytes
    cout<<" PC final: "<<vm.programa_contador()<<" | Instrucciones ejecutadas: "<<vm.instrucciones_ejecutadas()<<" ("<<vm.instrucciones_ejecutadas()*4<<" bytes)\n";

}


bool ejecutar_archivo(const fs::path& ruta)
{

    cout<<"\n=== "<<ruta.filename().string()<<" ===\n";
    VM_RegCore vm;
    vm.mostrar_pasos=true;
    auto resultado=vm.load_binary(ruta.string());
    if(resultado)
    {

        resultado=vm.run();

    }
    if(!resultado)
    {

        mostrar_error(resultado.error());
        return false;

    }
    mostrar_registros(vm);
    return true;

}

struct Resultado{

    expected<void,VMError>estado;
    string salida;//lo que imprime el print

};

//carga un .bin, lo ejecuta y guarda lo que se imprimio
Resultado correr(VM_RegCore& vm, const fs::path& ruta){

    REQUIRE(vm.load_binary(ruta.string()).has_value());

    ostringstream captura;
    auto original=cout.rdbuf(captura.rdbuf());
    auto estado=vm.run();
    cout.rdbuf(original);

    //segunda ejecucion. solo para mostrar lo que hace el archivo
    VM_RegCore visible;
    visible.mostrar_pasos=true;
    cout<<" Archivo: "<<ruta.filename().string()<<"\n";
    REQUIRE(visible.load_binary(ruta.string()).has_value());
    auto result=visible.run();
    if(result){
        mostrar_registros(visible);
    }else{
        mostrar_error(result.error());
    }

    return{estado,captura.str()};

}

string archivos_que_se_ejecutan_con_exito(VM_RegCore& vm,const string& nombre){

    auto r=correr(vm,carpetita/nombre);
    REQUIRE(r.estado.has_value());
    return r.salida;

}

void archivos_que_se_ejecutan_con_fallos(const fs::path& ruta, VMError esperado){

    VM_RegCore vm;
    auto r=correr(vm,ruta);
    REQUIRE_FALSE(r.estado.has_value());
    CHECK(r.estado.error()==esperado);

}

int registro(const VM_RegCore& vm,size_t indice){

    auto valor=vm.leer_registros(indice);
    REQUIRE(valor.has_value());
    return *valor;

}

//crea un .bin temporal para probar archivos corruptos
fs::path bin_temporal(const string& nombre,const vector<uint8_t>& bytes)
{
    auto ruta=fs::temp_directory_path()/nombre;
    ofstream archivo(ruta,ios::binary);
    archivo.write(reinterpret_cast<const char*>(bytes.data()),static_cast<streamsize>(bytes.size()));
    return ruta;
}

//aqui escribe el nombre de cada prueba antes de ejecutarla
struct Titulos:doctest::IReporter
{
    
    Titulos(const doctest::ContextOptions&){}
    void test_case_start(const doctest::TestCaseData& prueba)override{
        cout<<"\n --- "<<prueba.m_name<<" ---\n";
    }
    void report_query(const doctest::QueryData&) override{}
    void test_run_start() override{}
    void test_run_end(const doctest::TestRunStats&) override{}
    void test_case_reenter(const doctest::TestCaseData&) override{}
    void test_case_end(const doctest::CurrentTestCaseStats&) override{}
    void test_case_exception(const doctest::TestCaseException&) override{}
    void subcase_start(const doctest::SubcaseSignature&) override{}
    void subcase_end() override{}
    void log_assert(const doctest::AssertData&) override{}
    void log_message(const doctest::MessageData&) override{}
    void test_case_skipped(const doctest::TestCaseData&) override{}

};
REGISTER_LISTENER("titulos",1,Titulos);


//---------------- pruebas unitarias ----------------
TEST_CASE("la VM inicia con 16 registros en 0"){
    VM_RegCore vm;
    CHECK(vm.registros_contados()==16);
    CHECK(vm.programa_contador()==0);
    for(size_t i=0;i<16;i++) CHECK(registro(vm,i)==0);
}

TEST_CASE("HALT detiene la ejecucion"){
    VM_RegCore vm;
    archivos_que_se_ejecutan_con_exito(vm,"halt.bin");
    CHECK(vm.programa_contador()==4);
}

TEST_CASE("LOAD_IMM carga un valor"){
    VM_RegCore vm;
    archivos_que_se_ejecutan_con_exito(vm,"test.bin");
    CHECK(registro(vm,1)==10);
}

TEST_CASE("LOAD_IMM carga varios registros"){
    VM_RegCore vm;
    archivos_que_se_ejecutan_con_exito(vm,"multi_load.bin");
    CHECK(registro(vm,1)==10);
    CHECK(registro(vm,2)==25);
    CHECK(registro(vm,3)==100);
}

TEST_CASE("LOAD_IMM usa big-endian en R15"){
    VM_RegCore vm;
    archivos_que_se_ejecutan_con_exito(vm,"boundary.bin");
    CHECK(registro(vm,15)==0x1234);
}

TEST_CASE("MOV copia un registro"){
    VM_RegCore vm;
    archivos_que_se_ejecutan_con_exito(vm,"mov.bin");
    CHECK(registro(vm,2)==10);
}

TEST_CASE("MOV copia hacia R15"){
    VM_RegCore vm;
    archivos_que_se_ejecutan_con_exito(vm,"mov_boundary.bin");
    CHECK(registro(vm,15)==42);
}

TEST_CASE("ADD suma dos registros"){
    VM_RegCore vm;
    archivos_que_se_ejecutan_con_exito(vm,"add.bin");
    CHECK(registro(vm,3)==35);
}

TEST_CASE("ADD guarda en un registro origen"){
    VM_RegCore vm;
    archivos_que_se_ejecutan_con_exito(vm,"add_self.bin");
    CHECK(registro(vm,1)==35);
}

TEST_CASE("ADD con cero"){
    VM_RegCore vm;
    archivos_que_se_ejecutan_con_exito(vm,"add_zero.bin");
    CHECK(registro(vm,3)==10);
}

TEST_CASE("SUB resta dos registros"){
    VM_RegCore vm;
    archivos_que_se_ejecutan_con_exito(vm,"sub.bin");
    CHECK(registro(vm,3)==18);
}

TEST_CASE("SUB con resultado negativo"){
    VM_RegCore vm;
    archivos_que_se_ejecutan_con_exito(vm,"sub_negative.bin");
    CHECK(registro(vm,3)==-18);
}

TEST_CASE("SUB con resultado cero"){
    VM_RegCore vm;
    archivos_que_se_ejecutan_con_exito(vm,"sub_zero.bin");
    CHECK(registro(vm,3)==0);
}

TEST_CASE("SUB guarda en un registro origen"){
    VM_RegCore vm;
    archivos_que_se_ejecutan_con_exito(vm,"sub_self.bin");
    CHECK(registro(vm,1)==18);
}

TEST_CASE("PRINT muestra un registro"){
    VM_RegCore vm;
    CHECK(archivos_que_se_ejecutan_con_exito(vm,"print.bin")=="R1: 42\n");
}

TEST_CASE("PRINT muestra varios registros"){
    VM_RegCore vm;
    CHECK(archivos_que_se_ejecutan_con_exito(vm,"print_multiple.bin")=="R1: 42\nR2: 100\nR3: 250\n");
}

TEST_CASE("JMP_IF salta si la condicion es mayor a 0"){
    VM_RegCore vm;
    CHECK(archivos_que_se_ejecutan_con_exito(vm,"jmp_if_true.bin")=="R2: 42\n");
}

TEST_CASE("JMP_IF no salta si la condicion es 0"){
    VM_RegCore vm;
    CHECK(archivos_que_se_ejecutan_con_exito(vm,"jmp_if_false.bin")=="R2: 99\nR2: 42\n");
}

TEST_CASE("JMP_IF no salta con un valor negativo"){
    VM_RegCore vm;
    archivos_que_se_ejecutan_con_exito(vm,"jmp_if_negative_value.bin");
    CHECK(registro(vm,3)==-5);
    CHECK(registro(vm,4)==7);
}

TEST_CASE("JMP_IF hacia atras forma un ciclo"){
    VM_RegCore vm;
    CHECK(archivos_que_se_ejecutan_con_exito(vm,"jmp_if_backward.bin")=="R1: 3\nR1: 2\nR1: 1\n");
    CHECK(registro(vm,1)==0);
}

TEST_CASE("PC final y bytes ejecutados en un programa lineal"){
    VM_RegCore vm;
    archivos_que_se_ejecutan_con_exito(vm,"add.bin");
    CHECK(vm.programa_contador()==16);
    CHECK(vm.instrucciones_ejecutadas()==4);
}

TEST_CASE("un ciclo ejecuta mas instrucciones que las del archivo"){
    VM_RegCore vm;
    archivos_que_se_ejecutan_con_exito(vm,"jmp_if_backward.bin");
    CHECK(vm.programa_contador()==24);//el archivo mide 24 bytes
    CHECK(vm.instrucciones_ejecutadas()==12);//pero se ejecutaron 48 bytes
}

TEST_CASE("opcode corrupto"){
    archivos_que_se_ejecutan_con_fallos(carpetita/"invalid.bin",VMError::INVALID_OPCODE);
}

TEST_CASE("registros fuera de rango"){
    for(const char* nombre:{"invalid_reg.bin","mov_invalid_dest.bin","mov_invalid_source.bin",
        "add_invalid_dest.bin","sub_invalid_dest.bin","print_invalid.bin","jmp_if_invalid_reg.bin"})
    {
        CAPTURE(nombre);
        archivos_que_se_ejecutan_con_fallos(carpetita/nombre,VMError::REG_OUT_OF_BOUNDS);
    }
}

TEST_CASE("JMP_IF despues del final"){
    archivos_que_se_ejecutan_con_fallos(carpetita/"jmp_if_invalid_address.bin",VMError::CONTADOR_PROGRAMA_FUERA_DE_LIMITES);
}

TEST_CASE("JMP_IF antes del inicio"){
    archivos_que_se_ejecutan_con_fallos(carpetita/"jmp_if_backward_out.bin",VMError::CONTADOR_PROGRAMA_FUERA_DE_LIMITES);
}

TEST_CASE("JMP_IF a una direccion desalineada"){
    archivos_que_se_ejecutan_con_fallos(carpetita/"jmp_if_misaligned.bin",VMError::CONTADOR_PROGRAMA_FUERA_DE_LIMITES);
}

TEST_CASE("instruccion incompleta"){
    archivos_que_se_ejecutan_con_fallos(bin_temporal("incompleta.bin",{0x01,0x01}),VMError::CONTADOR_PROGRAMA_FUERA_DE_LIMITES);
}

TEST_CASE("programa sin HALT"){
    archivos_que_se_ejecutan_con_fallos(bin_temporal("sin_halt.bin",{0x01,0x01,0x00,0x0A}),VMError::CONTADOR_PROGRAMA_FUERA_DE_LIMITES);
}

TEST_CASE("archivo vacio"){
    VM_RegCore vm;
    auto carga=vm.load_binary(bin_temporal("vacio.bin",{}).string());
    REQUIRE_FALSE(carga.has_value());
    mostrar_error(carga.error());
    CHECK(carga.error()==VMError::ERROR_LECTURA_ARCHIVO);
}

TEST_CASE("archivo que no existe"){
    VM_RegCore vm;
    auto carga=vm.load_binary("no_existe.bin");
    REQUIRE_FALSE(carga.has_value());
    mostrar_error(carga.error());
    CHECK(carga.error()==VMError::FILE_NOT_FOUND);
}

TEST_CASE("leer un registro que no existe"){
    VM_RegCore vm;
    auto valor=vm.leer_registros(16);
    REQUIRE_FALSE(valor.has_value());
    CHECK(valor.error()==VMError::REG_OUT_OF_BOUNDS);
}


int ejecutar_pruebas(){

    doctest::Context contexto;
    return contexto.run();

}

int main(int argc,char* argv[])
{

    //con --tests corre las pruebas sin menu (lo usa ctest)
    if(argc>1&&string(argv[1])=="--tests")
    {
        return ejecutar_pruebas();
    }

    int opc=0;
    while (opc!=3)
    {

        cout<<"\n --- MENU VM-RegCore ----\n"
        <<"1. Ejecutar pruebas unitarias\n"
        <<"2. Ejecutar el archivo del main normal: ("<<archivo_main<<" )\n"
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
       
            case 1:ejecutar_pruebas();break;
            case 2:ejecutar_archivo(carpetita/archivo_main);break;
            case 3: cout<<"Saliendo...\n";break;
            default:cout<<"Opcion no valida\n";break;
    
        }
    }
    
    return 0;//>:(
}