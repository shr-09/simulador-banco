cmake_minimum_required(VERSION 3.30)
project(tarea8)

set(CMAKE_CXX_STANDARD 20)

add_executable(tarea8 main.cpp
        Banco.cpp
        Banco.h
        Cliente.cpp
        Cliente.h
        Cuenta.cpp
        Cuenta.h
        cuentaAhorros.cpp
        cuentaAhorros.h
        cuentaCorriente.cpp
        cuentaCorriente.h)
