//
// Created by Santiago Henao on 28/03/25.
//

#ifndef CUENTA_H
#define CUENTA_H

#include <iostream>
#include "json.hpp"

using namespace std;
using json = nlohmann::json;


class Cuenta {
protected:
    string tipo;
    int numeroUnico;
    int saldo;
    int idCliente;
public:
    Cuenta();

    Cuenta(int numero_unico, int saldo, int id_cliente);

    int get_numero_unico() const;

    int get_saldo() const;

    string get_tipo() const;

    int get_id_cliente() const;

    virtual int get_tasa_interes() const;

    virtual int get_lim_sobregiro() const;

    bool sumar(int cantidad);

    virtual bool retirar(int cantidad) = 0;

    virtual void mostrar() const;

    virtual json tojson() const;

    virtual void fromJson(const json &j);
};



#endif //CUENTA_H
