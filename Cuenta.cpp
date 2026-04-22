//
// Created by Santiago Henao on 28/03/25.
//

#include "Cuenta.h"


Cuenta::Cuenta() = default;

Cuenta::Cuenta(int numero_unico, int saldo, int id_cliente): numeroUnico(numero_unico),
                                                             saldo(saldo),
                                                             idCliente(id_cliente) {
}

int Cuenta::get_numero_unico() const {
    return numeroUnico;
}

int Cuenta::get_saldo() const {
    return saldo;
}

string Cuenta::get_tipo() const {
    return tipo;
}

int Cuenta::get_id_cliente() const {
    return idCliente;
}

int Cuenta::get_tasa_interes() const {
    return 0;
}

int Cuenta::get_lim_sobregiro() const {
    return 0;
}

bool Cuenta::sumar(int cantidad) {
    saldo += cantidad;
    cout << "Se depositó correctamente. Saldo: " << saldo << endl;
    return true;
}

void Cuenta::mostrar() const {
    cout << "Numero unico: " << get_numero_unico() << ", Saldo: " << get_saldo()
            << ", Tipo: " << get_tipo() << ", Id cliente: " << get_id_cliente();
}

json Cuenta::tojson() const {
    return {{"numeroUnico", numeroUnico}, {"saldo", saldo}, {"idCliente", idCliente}, {"tipo", tipo}};
}

void Cuenta::fromJson(const json &j) {      // Se usa value para verificar si hay o no hay elementos en ese campo
    numeroUnico = j.value("numeroUnico", 100);    // Se lee lo que haya en numeroUnico, pero si no hay nada se pone el 0 como default
    saldo = j.value("saldo", 0.0);
    idCliente = j.value("idCliente", 0);
    tipo = j.value("tipo", "corriente"); // "corriente" por defecto
}
