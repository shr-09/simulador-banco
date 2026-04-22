//
// Created by Santiago Henao on 28/03/25.
//

#ifndef CUENTAAHORROS_H
#define CUENTAAHORROS_H


#include "Cuenta.h"
#include "json.hpp"

using namespace std;
using json = nlohmann::json;


class cuentaAhorros: public Cuenta {
private:
    int tasaInteres;
public:
    cuentaAhorros();

    cuentaAhorros(int numero_unico, int saldo, int id_cliente, int tasa_interes);

    int get_tasa_interes() const override;

    void mostrar() const override;

    bool retirar(int cantidad) override;

    json tojson() const override;

    void fromJson(const json &j) override;
};



#endif //CUENTAAHORROS_H
