//
// Created by Santiago Henao on 28/03/25.
//

#ifndef BANCO_H
#define BANCO_H

#include <fstream>
#include <string>
#include <vector>
#include "Banco.h"
#include "Cliente.h"
#include "Cuenta.h"
#include "cuentaAhorros.h"
#include "cuentaCorriente.h"
#include "json.hpp"


using namespace std;
using json = nlohmann::json;


class Banco {
private:
    string nombre;
    vector<Cliente> clientes;   // Composición
    vector<Cuenta*> cuentas;    // Agregación
    int ultimoId = 1;
    int ultimoNumCuenta = 100;

public:
    Banco(const string &nombre);

    string get_nombre() const;

    int get_ultimo_id();

    int get_ultimo_num_cuenta();

    bool existeCliente(int idCliente) const;

    void agregarCliente(const string& nombre, const string& direccion);

    void agregarCuentaAhorro(int saldo, int idCliente, int tasaInteres);

    void agregarCuentaCorriente(int saldo, int idCliente, int limiteSobregiro);

    void retirar (int numCuenta, int cantidad);

    void sumar(int numCuenta, int cantidad);

    void mostrarClientes() const;

    void mostrarCuentas() const;

    void totalCientes() const;

    void totalCuentas() const;

    void promedioCuentas() const;

    void numCuentasAhorro() const;

    void numCuentasCorriente() const;

    void aplicarTasasInteres();

    void guardarJson(const string& nombreArchivo) const;

    void cargarJson(const string& nombreArchivo);
};



#endif //BANCO_H
