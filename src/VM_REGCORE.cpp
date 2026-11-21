#include"VM_REGCORE.h"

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