//
// Created by Santiago Henao on 28/03/25.
//

#ifndef CUENTACORRIENTE_H
#define CUENTACORRIENTE_H


#include "Cuenta.h"
#include "json.hpp"

using namespace std;
using json = nlohmann::json;


class cuentaCorriente: public Cuenta {
private:
    int limSobregiro;
public:
    cuentaCorriente();

    cuentaCorriente(int numero_unico, int saldo, int id_cliente, int lim_sobregiro);

    int get_lim_sobregiro() const override;

    void mostrar() const override;

    bool retirar(int cantidad) override;

    json tojson() const override;

    void fromJson(const json &j) override;
};



#endif //CUENTACORRIENTE_H
