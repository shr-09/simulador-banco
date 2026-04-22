//
// Created by Santiago Henao on 28/03/25.
//

#include "cuentaAhorros.h"


cuentaAhorros::cuentaAhorros() = default;

cuentaAhorros::cuentaAhorros(int numero_unico, int saldo, int id_cliente, int tasa_interes): Cuenta(numero_unico, saldo, id_cliente),
                                                                                             tasaInteres(tasa_interes) {
    tipo = "Ahorro";
}

int cuentaAhorros::get_tasa_interes() const {
    return tasaInteres;
}

void cuentaAhorros::mostrar() const {
    Cuenta::mostrar();
    cout << ", Tasa interes: " << tasaInteres << "%" << endl;
}

bool cuentaAhorros::retirar(int cantidad) {
    if (cantidad > saldo) {
        cerr << "Error: dinero insuficientes" << endl;
        return false;
    }
    saldo -= cantidad;
    return true;
}

json cuentaAhorros::tojson() const {
    json j = Cuenta::tojson();
    j["tasaInteres"] = tasaInteres;
    return j;
}

void cuentaAhorros::fromJson(const json &j) {
    Cuenta::fromJson(j);
    tasaInteres = j.value("tasaInteres", 10); // 5% por defecto
}
