# Sistema Bancario en C++

Sistema de gestión bancaria orientado a objetos desarrollado en C++. Permite administrar clientes, cuentas de ahorro y cuentas corrientes, con persistencia de datos en formato JSON.

---

## Estructura del Proyecto

```
├── main.cpp
├── Banco.h / Banco.cpp             # Clase principal del sistema
├── Cliente.h / Cliente.cpp         # Modelo de cliente
├── Cuenta.h / Cuenta.cpp           # Clase base abstracta para cuentas
├── cuentaAhorros.h / .cpp          # Cuenta de ahorros (hereda de Cuenta)
├── cuentaCorriente.h / .cpp        # Cuenta corriente (hereda de Cuenta)
└── json.hpp                        # Librería nlohmann/json (header-only)
```

---

## Compilación y Ejecución

### Requisitos
- Compilador C++17 o superior (g++, clang++)
- `json.hpp` de [nlohmann/json](https://github.com/nlohmann/json) en el directorio del proyecto

### Compilar

Estando en la carpeta raíz del proyecto (donde están todos los `.cpp` y `.h`):

```bash
g++ -std=c++17 -o banco main.cpp Banco.cpp Cliente.cpp Cuenta.cpp cuentaAhorros.cpp cuentaCorriente.cpp
```

> **Nota**: `json.hpp` debe estar en la misma carpeta. No se incluye en el comando porque es un header-only (solo `.hpp`, sin `.cpp`).

### Ejecutar

```bash
./banco
```

En Windows:
```bash
banco.exe
```

---

## ⚙️ Funcionalidades

### Gestión de Clientes
| Método | Descripción |
|---|---|
| `agregarCliente(nombre, direccion)` | Registra un nuevo cliente con ID autoincremental (comienza en 1) |
| `mostrarClientes()` | Lista todos los clientes registrados |
| `totalClientes()` | Muestra el conteo total de clientes |
| `existeCliente(idCliente)` | Verifica si un cliente existe por su ID |

### Gestión de Cuentas
| Método | Descripción |
|---|---|
| `agregarCuentaAhorro(saldo, idCliente, tasaInteres)` | Crea una cuenta de ahorro (número de cuenta comienza en 100) |
| `agregarCuentaCorriente(saldo, idCliente, limteSobregiro)` | Crea una cuenta corriente con límite de sobregiro |
| `mostrarCuentas()` | Lista todas las cuentas con sus detalles |
| `totalCuentas()` | Muestra el conteo total de cuentas |
| `numCuentasAhorro()` | Cuenta cuántas cuentas de tipo Ahorro existen |
| `numCuentasCorriente()` | Cuenta cuántas cuentas de tipo Corriente existen |

### Operaciones Bancarias
| Método | Descripción |
|---|---|
| `sumar(numCuenta, cantidad)` | Deposita un monto en la cuenta indicada |
| `retirar(numCuenta, cantidad)` | Retira un monto (valida saldo en ahorro / sobregiro en corriente) |
| `promedioCuentas()` | Calcula el promedio de saldo entre todas las cuentas |
| `aplicarTasasInteres()` | Aplica la tasa de interés a todas las cuentas de ahorro |

### Persistencia JSON
| Método | Descripción |
|---|---|
| `guardarJson(nombreArchivo)` | Exporta todo el estado del banco a un archivo `.json` |
| `cargarJson(nombreArchivo)` | Importa el estado del banco desde un archivo `.json` |

---

## Estructura del Archivo JSON

Al guardar con `guardarJson("datos.json")`, se genera un archivo con la siguiente estructura:

```json
{
    "nombreBanco": "datos.json",
    "clientes": [
        {
            "id": 1,
            "nombre": "Carlos Pérez",
            "direccion": "Calle 10 #5-20"
        },
        {
            "id": 2,
            "nombre": "Ana Gómez",
            "direccion": "Carrera 8 #12-45"
        }
    ],
    "cuentas": [
        {
            "numeroUnico": 100,
            "saldo": 500000,
            "idCliente": 1,
            "tipo": "Ahorro",
            "tasaInteres": 5
        },
        {
            "numeroUnico": 101,
            "saldo": 200000,
            "idCliente": 2,
            "tipo": "Corriente",
            "limteSobregiro": 1000
        }
    ]
}
```

### Descripción de los campos JSON

#### Raíz
| Campo | Tipo | Descripción |
|---|---|---|
| `nombreBanco` | `string` | Nombre del archivo usado al guardar |
| `clientes` | `array` | Lista de todos los clientes registrados |
| `cuentas` | `array` | Lista de todas las cuentas registradas |

#### Objeto `cliente`
| Campo | Tipo | Descripción |
|---|---|---|
| `id` | `int` | Identificador único del cliente (autoincremental desde 1) |
| `nombre` | `string` | Nombre completo del cliente |
| `direccion` | `string` | Dirección del cliente |

#### Objeto `cuenta` (campos comunes)
| Campo | Tipo | Descripción |
|---|---|---|
| `numeroUnico` | `int` | Número identificador de la cuenta (autoincremental desde 100) |
| `saldo` | `int` | Saldo actual de la cuenta |
| `idCliente` | `int` | ID del cliente propietario de la cuenta |
| `tipo` | `string` | Tipo de cuenta: `"Ahorro"` o `"Corriente"` |

#### Campos exclusivos según tipo
| Campo | Tipo | Aplica a | Descripción |
|---|---|---|---|
| `tasaInteres` | `int` | `Ahorro` | Tasa de interés en porcentaje (ej. `5` = 5%) |
| `limteSobregiro` | `int` | `Corriente` | Límite máximo de sobregiro permitido |

---

## Diseño Orientado a Objetos

El proyecto aplica los pilares de la POO:

- **Herencia**: `cuentaAhorros` y `cuentaCorriente` heredan de la clase abstracta `Cuenta`.
- **Polimorfismo**: El método `retirar()` es virtual puro en `Cuenta` y cada subclase implementa su propia lógica (saldo mínimo en ahorro, sobregiro en corriente).
- **Composición**: `Banco` contiene un `vector<Cliente>` (los clientes pertenecen al banco).
- **Agregación**: `Banco` contiene un `vector<Cuenta*>` con punteros a cuentas polimórficas.
- **Encapsulamiento**: Todos los atributos son privados/protegidos con acceso mediante getters.

---

## Notas

- Los IDs de clientes comienzan en `1` y los números de cuenta en `100`, ambos autoincrementales.
- Al cargar desde JSON, los contadores `ultimoId` y `ultimoNumCuenta` se sincronizan automáticamente para evitar colisiones.
- La librería `json.hpp` debe estar presente en el mismo directorio de compilación.
- Si se intenta retirar más del saldo disponible en una cuenta de ahorro, la operación falla con un mensaje de error.