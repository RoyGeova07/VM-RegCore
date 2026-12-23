#include"VM_REGCORE.h"
#include<fstream>
#include<iostream>

using std::common_type_t;
using std::cout;
using std::decay_t;
using std::expected;
using std::get_if;
using std::ifstream;
using std::ios;
using std::is_same_v;
using std::move;
using std::size_t;
using std::streampos;
using std::streamsize;
using std::string;
using std::uint8_t;
using std::uint16_t;
using std::int16_t;
using std::unexpected;
using std::vector;
using std::visit;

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

//cada instruccion mide 4 bytes, entonces bytes ejecutados=pasos*4
size_t VM_RegCore::instrucciones_ejecutadas()const{

    return pasos;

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
    detenido=false;
    pasos=0;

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

        case static_cast<uint8_t>(Opcode::LOAD_IMM):
            return Opcode::LOAD_IMM;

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

expected<void,VMError>VM_RegCore::execute(Opcode opcode,const Operandos& operandos)
{

    switch (opcode)
    {
    
    case Opcode::LOAD_IMM:
    {
        size_t reg_destino=operandos[0];
        if(reg_destino>=registers.size())
        {

            return unexpected(VMError::REG_OUT_OF_BOUNDS);

        }
        uint16_t valor=static_cast<uint16_t>((operandos[1]<<8|operandos[2]));
        registers[reg_destino]=static_cast<int>(valor);
        return{};//la funcion termino con exito

    }
    case Opcode::MOV:
    {

        size_t reg_destino=operandos[0];
        size_t reg_origen=operandos[1];
        if(reg_destino>=registers.size()||reg_origen>=registers.size())
        {

            return unexpected(VMError::REG_OUT_OF_BOUNDS);

        }
        registers[reg_destino]=registers[reg_origen];
        return{};

    }
    case Opcode::PRINT:
    {

        //identificar registro 
        size_t reg_origen=operandos[0];
        if(reg_origen>=registers.size())//validar que el registro exista
        {

            return unexpected(VMError::REG_OUT_OF_BOUNDS);

        }
        cout<<"R"<<reg_origen<<": ";
        //se usa visit,porque el registro se almacena en RegisterData, que es un variant
        visit([](const auto& valor)
        {

            cout<<valor;

        },registers[reg_origen]);
        cout<<"\n";
        return{};

    }

    case Opcode::HALT:

        detenido=true;
        return{};

    case Opcode::ADD:
    {

        size_t reg_destino=operandos[0];
        size_t reg_origen1=operandos[1];
        size_t reg_origen2=operandos[2];

        if(reg_destino>=registers.size()||reg_origen1>=registers.size()||reg_origen2>=registers.size())
        {

            return unexpected(VMError::REG_OUT_OF_BOUNDS);

        }
        //se visita los 2 datos de registros simultaneamente 
        return visit([&](const auto& valor1,const auto& valor2)->expected<void,VMError>{


            using tipo_de_dato_1=decay_t<decltype(valor1)>;
            using tipo_de_dato_2=decay_t<decltype(valor2)>;

            //se comprueba que ambos valores sean int o float
            if constexpr((is_same_v<tipo_de_dato_1,int>||is_same_v<tipo_de_dato_1,float>)&&(is_same_v<tipo_de_dato_2,int>||is_same_v<tipo_de_dato_2,float>)){
                
                registers[reg_destino]=valor1+valor2;
                return{};
                
            }else{

                return unexpected(VMError::TYPE_MISMATCH);

            }


        },registers[reg_origen1],registers[reg_origen2]);


    }
    case Opcode::SUB:
    {

        size_t reg_destino=operandos[0];
        size_t reg_origen1=operandos[1];
        size_t reg_origen2=operandos[2];

        if(reg_destino>=registers.size()||reg_origen1>=registers.size()||reg_origen2>=registers.size())
        {

            return unexpected(VMError::REG_OUT_OF_BOUNDS);

        }
        return visit([&](const auto& valor1,const auto& valor2)->expected<void,VMError>{


            using tipo_de_dato_1=decay_t<decltype(valor1)>;
            using tipo_de_dato_2=decay_t<decltype(valor2)>;

            //se comprueba que ambos valores sean int o float
            if constexpr((is_same_v<tipo_de_dato_1,int>||is_same_v<tipo_de_dato_1,float>)&&(is_same_v<tipo_de_dato_2,int>||is_same_v<tipo_de_dato_2,float>)){
                
                registers[reg_destino]=valor1-valor2;
                return{};
            }else{

                return unexpected(VMError::TYPE_MISMATCH);

            }


        },registers[reg_origen1],registers[reg_origen2]);

    }
    case Opcode::JMP_IF:
    {

        //se obtiene el registro que contiene la condicion
        size_t reg_condicion=operandos[0];

        //se valida que el registro exista
        if(reg_condicion>=registers.size())
        {

            return unexpected(VMError::REG_OUT_OF_BOUNDS);

        }
        //se obtiene el valor entero del registro
        //se usa get_if, porque registerdata es un variant, que puede almacenar distintos tipos, get_if me permite comprobar 
        //si realmente contiene un entero sin provocar una excepcion
        auto valor=get_if<int>(&registers[reg_condicion]);
        if(valor==nullptr)
        {

            return unexpected(VMError::TYPE_MISMATCH);

        }
        //se reconstruye el offset (16 bits), para permitir saltos hacia atras
        int16_t offset=static_cast<uint16_t>(static_cast<int16_t>(operandos[1]<<8)|static_cast<uint16_t>(operandos[2]));
        if(*valor>0)
        {

            //salto relativo en bytes, aqui ya en este punto pc ya apunta a la siguiente instruccion
            long long pc_actual=static_cast<long long>(pc)-4;
            long long destino=pc_actual+offset;

            //se comprueba que la direccion sea valida
            if(destino<0||destino>=static_cast<long long>(instruction_memory.size())||destino%4!=0){

                return unexpected(VMError::CONTADOR_PROGRAMA_FUERA_DE_LIMITES);

            }
            pc=static_cast<size_t>(destino);

        }
        return{};

    }

    
    default:
        return unexpected(VMError::INSTRUCCION_NO_IMPLEMENTADA);
    }  

}

expected<void,VMError>VM_RegCore::run()
{

    detenido=false;
    pasos=0;
    while(!detenido)
    {

        //fetch del opcode
        auto opcode_byte=fetch();
        if(!opcode_byte)
        {

            return unexpected(opcode_byte.error());

        }

        //decode del opcode
        auto opcode=decode(*opcode_byte);
        if(!opcode)
        {

            return unexpected(opcode.error());

        }
        //consumir los 3 bytes restantes, de la instruccion de 32 bits
        Operandos operandos{};
        for(int i=0;i<operandos.size();i++)
        {

            auto operand_byte=fetch();
            if(!operand_byte)
            {

                return unexpected(operand_byte.error());

            }
            operandos[i]=*operand_byte;

        }

        //aqui se explica la instruccion antes de que se ejecute
        size_t inicio=pc-4;//byte donde empieza
        size_t a=operandos[0],b=operandos[1],d=operandos[2];
        if(mostrar_pasos){

            cout<<" ["<<inicio<<"] ";
            switch(*opcode){

                case Opcode::LOAD_IMM: cout<<"CARGA R"<<a<<" = "<<(b<<8|d);break;
                case Opcode::MOV: cout<<"COPIA R"<<b<<" en R"<<a;break;
                case Opcode::ADD: cout<<"SUMA R"<<a<<" = R"<<b<<" + R"<<d;break;
                case Opcode::SUB: cout<<"RESTA R"<<a<<" = R"<<b<<" - R"<<d;break;
                case Opcode::JMP_IF: cout<<"JMP_IF R"<<a;break;
                case Opcode::PRINT: cout<<"IMPRIME ";break;
                case Opcode::HALT: cout<<"HALT: fin del programa";break;

            }

        }

        //execute
        auto execution_result=execute(*opcode,operandos);
        if(!execution_result)
        {

            if(mostrar_pasos)
                cout<<" -> fallo\n";
            return unexpected(execution_result.error());

        }
        ++pasos;

        //se muestre lo que paso despues de ejecutar
        if(mostrar_pasos){

            if(*opcode==Opcode::ADD||*opcode==Opcode::SUB||*opcode==Opcode::MOV){

                cout<<" -> R"<<a<<" = ";
                visit([](const auto& valor){cout<<valor;},registers[a]);

            }
            if(*opcode==Opcode::JMP_IF){

                if(pc==inicio+4){
                    cout<<" -> no salta";
                }else{
                    cout<<" -> salta al byte "<<pc;
                }

            }
            if(*opcode!=Opcode::PRINT)//EL PRINT YA HACE SU SALTO DE LINEA
                cout<<"\n";

        }

    }
    return{};

}

expected<int,VMError>VM_RegCore::leer_registros(size_t indice)const
{

    if(indice>=registers.size())
    {

        return unexpected(VMError::REG_OUT_OF_BOUNDS);

    }
    auto valor=get_if<int>(&registers[indice]);
    if(valor==nullptr)
    {

        return unexpected(VMError::TYPE_MISMATCH);

    }
    return *valor;

}