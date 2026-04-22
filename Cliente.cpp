//
// Created by Santiago Henao on 28/03/25.
//

#include "Cliente.h"

Cliente::Cliente() = default;

Cliente::Cliente(int id, const string &nombre, const string &direccion): id(id),
                                                                         nombre(nombre),
                                                                         direccion(direccion) {
}

int Cliente::get_id() const {
    return id;
}

string Cliente::get_nombre() const {
    return nombre;
}

string Cliente::get_direccion() const {
    return direccion;
}

json Cliente::tojson() const {
    return {{"id", id}, {"nombre", nombre}, {"direccion", direccion}};
}

void Cliente::fromJson(const json &j) {
    id = j.value("id", 0);                  // Si no existe "id", usa 0
    nombre = j.value("nombre", "");          // Si no existe "nombre", usa ""
    direccion = j.value("direccion", "");    // Si no existe "direccion", usa ""
}