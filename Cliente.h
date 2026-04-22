//
// Created by Santiago Henao on 28/03/25.
//

#ifndef CLIENTE_H
#define CLIENTE_H

#include "Cliente.h"
#include <string>
#include <vector>
#include "json.hpp"


using namespace std;
using json = nlohmann::json;

class Cliente{
private:
    int id;
    string nombre;
    string direccion;
public:
    Cliente();        // Para Cliente cliente

    Cliente(int id, const string &nombre, const string &direccion);

    int get_id() const;

    string get_nombre() const;

    string get_direccion() const;

    json tojson() const;

    void fromJson(const json &j);
};



#endif //CLIENTE_H
