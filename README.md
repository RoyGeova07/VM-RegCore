# VM-RegCore

### Máquina virtual basada en registros, escrita en C++23

![C++23](https://img.shields.io/badge/C%2B%2B-23-00599C?logo=cplusplus&logoColor=white)
![CMake](https://img.shields.io/badge/CMake-3.20%2B-064F8C?logo=cmake&logoColor=white)
![Tests](https://img.shields.io/badge/pruebas-DocTest-brightgreen)
![Arquitectura](https://img.shields.io/badge/arquitectura-registros%20(R0--R15)-blueviolet)

| | |
|---|---|
| **Estudiante** |  [Roy Umaña](https://github.com/RoyGeova07) |
| **Clase** | Lenguajes de Programación |
| **Docente** | [Ing. Jose Isaac Orellana Velasquez](https://github.com/isaacorellanaunitec) |
| **Periodo** | II - 2026 |
| **Universidad** | UNITEC, San Pedro Sula |

---

## Contenido

1. [¿Qué es VM-RegCore?](#qué-es-vm-regcore)
2. [Características](#características)
3. [Cómo funciona](#cómo-funciona)
4. [Conjunto de instrucciones (ISA)](#conjunto-de-instrucciones-isa)
5. [Requisitos](#requisitos)
6. [Compilación](#compilación)
7. [Uso](#uso)
8. [Pruebas unitarias](#pruebas-unitarias)
9. [Códigos de error](#códigos-de-error)
10. [Estructura del repositorio](#estructura-del-repositorio)
11. [Qué se aprende con este proyecto](#qué-se-aprende-con-este-proyecto)

---

## ¿Qué es VM-RegCore?

VM-RegCore es una **máquina virtual** que ejecuta programas escritos directamente en **bytecode binario**. A diferencia de un intérprete de texto, no lee código fuente: lee un archivo `.bin` formado por bytes (opcodes en hexadecimal), los decodifica y los ejecuta, como lo haría un procesador real.

Es una máquina **basada en registros** (como Lua o Dalvik, la máquina virtual de Android), no en pila: tiene **16 registros (R0 a R15)** donde guarda sus datos.

Por ejemplo, este archivo de 20 bytes suma 10 y 20 e imprime el resultado:

```
01 01 00 0A    LOAD_IMM R1, 10
01 02 00 14    LOAD_IMM R2, 20
03 03 01 02    ADD      R3, R1, R2
06 03 00 00    PRINT    R3          ->  R3: 30
FF 00 00 00    HALT
```

## Características

- **Lectura binaria en bloque**: el programa se carga a un `std::vector<uint8_t>` sin leer texto (no se usa `std::getline` ni cadenas).
- **Ciclo Fetch-Decode-Execute** completo, con un contador de programa (PC) propio.
- **Registros dinámicos** con `std::variant<int, float, std::string, HeapPointer>`.
- **Manejo de errores sin excepciones**, con `std::expected` y un `enum class VMError`.
- **Validación de tipos** en `ADD` y `SUB` mediante `std::visit`.
- **Saltos condicionales** relativos, hacia adelante y hacia atrás, que permiten hacer ciclos.
- **Lectura big-endian** de los valores de 16 bits.
- **Modo detallado** que explica cada instrucción mientras se ejecuta.
- **32 pruebas unitarias** con DocTest, incluyendo archivos corruptos, vacíos e incompletos.
- **30 programas `.bin` de ejemplo** listos para ejecutar.

## Cómo funciona

```mermaid
flowchart LR
    A[Archivo .bin] --> B[Carga en memoria<br/>vector de bytes]
    B --> C[FETCH<br/>lee 4 bytes]
    C --> D[DECODE<br/>identifica el opcode]
    D --> E[EXECUTE<br/>realiza la operación]
    E -->|HALT| F[Fin]
    E -->|siguiente instrucción| C
```

| Etapa | Qué hace |
|---|---|
| **Carga** | Lee el `.bin` y guarda sus bytes en la memoria virtual. El PC inicia en 0. |
| **Fetch** | Lee un byte y avanza el PC. Se repite 4 veces por instrucción. |
| **Decode** | El primer byte es el opcode: indica qué instrucción es. |
| **Execute** | Valida los argumentos, realiza la operación y actualiza registros o PC. |

Cada instrucción mide **exactamente 4 bytes**: un opcode y tres argumentos. Los valores de 16 bits se guardan con el byte alto primero (**big-endian**): `01 2C` es 300.

## Conjunto de instrucciones (ISA)

| Opcode | Instrucción | Argumentos | Qué hace |
|:---:|---|---|---|
| `0x01` | `LOAD_IMM` | destino, alto, bajo | Carga un entero de 16 bits (0 a 65535) en un registro |
| `0x02` | `MOV` | destino, origen, `00` | Copia el contenido de un registro a otro |
| `0x03` | `ADD` | destino, origen1, origen2 | Suma dos registros (`int` o `float`) |
| `0x04` | `SUB` | destino, origen1, origen2 | Resta `origen1 - origen2` |
| `0x05` | `JMP_IF` | condición, alto, bajo | Si el registro es mayor que 0, salta (offset en bytes, con signo) |
| `0x06` | `PRINT` | origen, `00`, `00` | Imprime un registro, resolviendo su tipo |
| `0xFF` | `HALT` | `00`, `00`, `00` | Termina la ejecución |


> [!NOTE]
> **Notas sobre `JMP_IF`:** el offset se cuenta en bytes desde la propia instrucción, puede ser negativo, y el destino debe estar dentro del programa y ser múltiplo de 4.

## Requisitos

| Herramienta | Versión |
|---|---|
| Compilador con soporte de C++23 y `std::expected` | g++ 12 o superior (o equivalente) |
| CMake | 3.20 o superior |
| Generador de compilación | Ninja o Make |
| Git | Para clonar el repositorio |

La librería de pruebas **DocTest** ya viene incluida en `tests/doctest.h`: no hay que instalar nada más.

En Windows se usó **MSYS2 (UCRT64)** con `g++`, CMake y Ninja.

## Compilación

Desde la carpeta raíz del proyecto:

```bash
cmake -S . -B build
cmake --build build
```

Se generan dos ejecutables dentro de `build/`:

| Ejecutable | Para qué sirve |
|---|---|
| `VM_RegCore_App` | Ejecuta un programa `.bin` y muestra los registros |
| `VM_RegCore_Tests` | Menú con las pruebas unitarias |

## Uso

> [!IMPORTANT]
> **Ejecuta los programas desde la **carpeta raíz** del proyecto, porque `main.cpp` usa una ruta relativa.**

### Programa principal

```bash
# Windows (PowerShell)
.\build\VM_RegCore_App.exe

# Linux / macOS
./build/VM_RegCore_App
```

Carga `archivos_binarios/add.bin` y muestra:

```
Programa cargado correctamente
Programa ejecutado correctamente
R1: 10
R2: 25
R3: 35
R4: 0
R5: 0
PC final: 16
```

Para probar otro programa, cambia el nombre del archivo en la llamada a `load_binary` de `main.cpp` y vuelve a compilar.

### Crear tu propio programa

Un programa es simplemente un archivo de bytes. Por ejemplo, para sumar 10 y 20:

**PowerShell**

```powershell
[IO.File]::WriteAllBytes("$PWD\archivos_binarios\ejemplo.bin", [byte[]](
  0x01,0x01,0x00,0x0A,
  0x01,0x02,0x00,0x14,
  0x03,0x03,0x01,0x02,
  0x06,0x03,0x00,0x00,
  0xFF,0x00,0x00,0x00))
```

**Bash**

```bash
printf '\x01\x01\x00\x0A\x01\x02\x00\x14\x03\x03\x01\x02\x06\x03\x00\x00\xFF\x00\x00\x00' > archivos_binarios/ejemplo.bin
```

Después indica `archivos_binarios/ejemplo.bin` en `main.cpp`, compila y ejecuta: la salida incluye `R3: 30`.

### Ejemplo de ciclo (cuenta regresiva)

```
[0]  01 01 00 03    LOAD_IMM R1, 3
[4]  01 02 00 01    LOAD_IMM R2, 1
[8]  06 01 00 00    PRINT    R1
[12] 04 01 01 02    SUB      R1, R1, R2
[16] 05 01 FF F8    JMP_IF   R1, -8      (si R1 > 0, vuelve al byte 8)
[20] FF 00 00 00    HALT
```

Imprime `3`, `2` y `1`. Cuando R1 llega a 0, el salto deja de cumplirse y el programa termina.

## Pruebas unitarias

```bash
# Windows (PowerShell)
.\build\VM_RegCore_Tests.exe

# Linux / macOS
./build/VM_RegCore_Tests
```

Se abre un menú:

```
--- MENU VM-RegCore ----
1. Ejecutar pruebas unitarias
2. Ejecutar el archivo del main normal: (add.bin )
3. Salir
```

- **Opción 1:** corre las 32 pruebas. Para cada una muestra su nombre, lo que hace cada instrucción, los registros R1, R2 y R3, el PC final y los bytes ejecutados. Al terminar, DocTest muestra el resumen (`Status: SUCCESS!`).
- **Opción 2:** ejecuta `add.bin` en modo detallado.

También se pueden correr sin menú, por ejemplo para automatizarlas:

```bash
ctest --test-dir build
```

Ejemplo de la salida detallada:

```
 --- JMP_IF hacia atras forma un ciclo ---
 Archivo: jmp_if_backward.bin
 [0] CARGA R1 = 3
 [4] CARGA R2 = 1
 [8] IMPRIME R1: 3
 [12] RESTA R1 = R1 - R2 -> R1 = 2
 [16] JMP_IF R1 -> salta al byte 8
 ...
 Exito -> R1=0 R2=1 R3=0
 PC final: 24 | Instrucciones ejecutadas: 12 (48 bytes)
```

Las pruebas cubren las siete instrucciones, los saltos (hacia adelante, hacia atrás y a destinos inválidos), registros fuera de rango, opcodes corruptos, instrucciones incompletas, programas sin `HALT`, y archivos vacíos o inexistentes.

## Códigos de error

La VM nunca lanza excepciones: cada función devuelve un `std::expected` con un `VMError`.

| Código | Error | Cuándo ocurre |
|:---:|---|---|
| 0 | `INVALID_OPCODE` | El primer byte no corresponde a ninguna instrucción |
| 1 | `REG_OUT_OF_BOUNDS` | Se usa un registro mayor que R15 |
| 2 | `DIVISION_BY_ZERO` | Reservado (la ISA actual no tiene división) |
| 3 | `TYPE_MISMATCH` | El tipo del registro no permite la operación |
| 4 | `FILE_NOT_FOUND` | No se pudo abrir el archivo |
| 5 | `ERROR_LECTURA_ARCHIVO` | El archivo está vacío o falló la lectura |
| 6 | `CONTADOR_PROGRAMA_FUERA_DE_LIMITES` | Salto inválido, instrucción incompleta o falta `HALT` |
| 7 | `INSTRUCCION_NO_IMPLEMENTADA` | Opcode válido sin lógica de ejecución |

## Estructura del repositorio

```
.
├── CMakeLists.txt              # Configuración de construcción (C++23)
├── main.cpp                    # Programa principal
├── include/
│   └── VM_REGCORE.h            # Definición de la VM, registros y errores
├── src/
│   └── VM_REGCORE.cpp          # Lectura binaria y ciclo Fetch-Decode-Execute
├── tests/
│   ├── doctest.h               # Librería de pruebas (DocTest)
│   └── test_main.cpp           # Menú y 32 pruebas unitarias
├── archivos_binarios/          # 30 programas .bin de ejemplo y de prueba
├── contenido_archivos_bin.ipynb  # Explicación de cada archivo .bin
└── README.md
```

## Qué se aprende con este proyecto

- **Cómo funciona una máquina virtual por dentro**: el ciclo Fetch-Decode-Execute y el contador de programa.
- **Arquitectura de registros** frente a una basada en pila.
- **Manipulación binaria**: lectura de bytes, desplazamientos de bits (`<<`, `|`) y **endianness**.
- **C++ moderno**: `std::variant`, `std::visit`, `std::expected`, `if constexpr` y `enum class`.
- **Manejo de errores robusto**, validando cada registro, tipo y salto antes de usarlo.
- **Pruebas unitarias (TDD)** con DocTest, incluyendo casos de entrada corrupta.
- **CMake** como sistema de construcción.

---

<sub>Proyecto desarrollado por **Roy Umaña** para la clase de Lenguajes de Programación, UNITEC.</sub>
