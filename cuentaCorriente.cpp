//
// Created by Santiago Henao on 28/03/25.
//

#include "cuentaCorriente.h"


cuentaCorriente::cuentaCorriente() = default;

cuentaCorriente::cuentaCorriente(int numero_unico, int saldo, int id_cliente, int lim_sobregiro): Cuenta(numero_unico, saldo, id_cliente),
                                                                                                  limSobregiro(lim_sobregiro) {
    tipo = "Corriente";
}

int cuentaCorriente::get_lim_sobregiro() const {
    return limSobregiro;
}

void cuentaCorriente::mostrar() const {
    Cuenta::mostrar();
    cout << ", Limite sobregiro: " << limSobregiro << endl;
}

bool cuentaCorriente::retirar(int cantidad) {
    int nuevoSaldo = saldo - cantidad;

    if (nuevoSaldo < -limSobregiro) {
        cout << "Error: Excede el límite de sobregiro. Saldo actual: " << saldo << endl;
        return false;
    }
    saldo = nuevoSaldo;
    cout << "Se hizo el retiro correctamente. Saldo: " << saldo << endl;
    return true;


    // int disponible = saldo + limSobregiro;
    // if (cantidad > disponible) {
    //     cout << "Error: Excede límite de sobregiro" << endl;
    //     return false;
    // }
    // saldo -= cantidad;
    // return true;
}

json cuentaCorriente::tojson() const {
    json j = Cuenta::tojson();
    j["limteSobregiro"] = limSobregiro;
    return j;
}

void cuentaCorriente::fromJson(const json &j) {
    Cuenta::fromJson(j);
    limSobregiro = j.value("limiteSobregiro", 1000); // $1000 por defecto
}
