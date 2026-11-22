#include"VM_REGCORE.h"
#include<fstream>
using namespace std;

VM_RegCore::VM_RegCore():registers(16,RegisterData{0}),instruction_memory{},pc(0)
{



}

//devuelve cuanto registros existen
size_t VM_RegCore::registros_contados()const
{

    return registers.size();

}

//devuelve la posicion actual de la ejecucion 
size_t VM_RegCore::programa_contador()const
{

    return pc;

}

//devuelve cuantos bytes teengo almacenados
size_t VM_RegCore::tamanio_memoria()const
{

    return instruction_memory.size();

}

expected<void,VMError>VM_RegCore::load_binary(const string& filename)
{

    ifstream file(filename,ios::binary);
    if(!file)
    {

        return unexpected(VMError::FILE_NOT_FOUND);

    }

    file.seekg(0,ios::end);
    streampos end_position=file.tellg();

    if(end_position<0)
    {

        return unexpected(VMError::ERROR_LECTURA_ARCHIVO);

    }
    
    size_t file_size=static_cast<size_t>(end_position);
    file.seekg(0,ios::beg);

    if(!file_size)
    {

        return unexpected(VMError::ERROR_LECTURA_ARCHIVO);

    }

    vector<uint8_t>buffer(file_size);
    if(file_size>0)
    {

        file.read(reinterpret_cast<char*>(buffer.data()),static_cast<streamsize>(file_size));

    }
    if(!file||static_cast<size_t>(file.gcount())!=file_size)
    {

        return unexpected(VMError::ERROR_LECTURA_ARCHIVO);

    }

    instruction_memory=move(buffer);
    pc=0;

    return{};

}

expected<uint8_t,VMError>VM_RegCore::fetch()
{

    if(pc>=instruction_memory.size())
    {

        return unexpected(VMError::CONTADOR_PROGRAMA_FUERA_DE_LIMITES);

    }
    uint8_t byte=instruction_memory[pc];

    ++pc;

    return byte;

}

expected<Opcode,VMError>VM_RegCore::decode(uint8_t opcode)
{

    switch(opcode)
    {

        case static_cast<uint8_t>(Opcode::LOAD_IM):
            return Opcode::LOAD_IM;

        case static_cast<uint8_t>(Opcode::MOV):
            return Opcode::MOV;

        case static_cast<uint8_t>(Opcode::ADD):
            return Opcode::ADD;

        case static_cast<uint8_t>(Opcode::SUB):
            return Opcode::SUB;

        case static_cast<uint8_t>(Opcode::JMP_IF):
            return Opcode::JMP_IF;

        case static_cast<uint8_t>(Opcode::PRINT):
            return Opcode::PRINT;

        case static_cast<uint8_t>(Opcode::HALT):
            return Opcode::HALT;

        default:
            return unexpected(VMError::INVALID_OPCODE);

    }

}