#ifndef VM_REGCORE_H
#define VM_REGCORE_H

#include <cstddef>
#include <vector>
#include <cstdint>
#include <variant>
#include <string>
#include <expected>
#include <span>
#include<array>
#include<type_traits>

//opcode: es un numero que identifica una instruccion
enum class Opcode:uint8_t
{

    LOAD_IMM=0x01,//cargar valor 
    MOV=0x02,//copiar valor
    ADD=0x03,//Sumar
    SUB=0x04,//Resta
    JMP_IF=0x05,//Saltar condicionalmente
    PRINT=0x06,//Mostrar valor
    HALT=0xFF//detener ejecucion

};

// Tipos de errores que la VM puede devolver
enum class VMError {
    INVALID_OPCODE,
    REG_OUT_OF_BOUNDS,
    DIVISION_BY_ZERO,
    TYPE_MISMATCH,
    FILE_NOT_FOUND,
    ERROR_LECTURA_ARCHIVO,
    CONTADOR_PROGRAMA_FUERA_DE_LIMITES,
    INSTRUCCION_NO_IMPLEMENTADA,
};

// Puntero simulado para gestión de memoria futura
using HeapPointer = size_t;


using Operandos=std::array<uint8_t,3>;

// Banco de registros dinámico usando std::variant (C++17/23)
using RegisterData = std::variant<int, float, std::string, HeapPointer>;

class VM_RegCore {
private:
    // Banco de 16 registros (R0 a R15)
    std::vector<RegisterData> registers;
    
    // Memoria RAM virtual (almacena el bytecode binario)
    std::vector<uint8_t> instruction_memory;
    
    // Program Counter
    size_t pc;
    bool detenido=false;
    size_t pasos=0;//instrucciones ejecutadas

public:
    // Constructor: Inicializa los 16 registros y el PC en 0
    VM_RegCore();

    bool mostrar_pasos=false;

    // Carga un archivo .bin a la memoria de instrucciones
    // Prohibido usar std::getline. Se debe leer a nivel de bytes.
    std::expected<void, VMError> load_binary(const std::string& filename);

    // Ciclo principal de ejecución (Fetch - Decode - Execute)
    std::expected<void, VMError> run();//coordina las funciones

    size_t registros_contados()const;
    size_t programa_contador()const;
    size_t tamanio_memoria()const;
    size_t instrucciones_ejecutadas()const;//indica cuantas insutrcciones se ejecutaron en run 

    std::expected<uint8_t, VMError> fetch();
    
    std::expected<Opcode,VMError>decode(uint8_t opcode);
    std::expected<int,VMError>leer_registros(std::size_t indice)const;
private:
    
    // Funciones auxiliares que el estudiante debe implementar en el .cpp
    std::expected<void, VMError> execute_instruction(uint8_t opcode);
    std::expected<void,VMError>execute(Opcode opcode,const Operandos& operandos);//realiza la operacion

};

#endif // VM_REGCORE_H
