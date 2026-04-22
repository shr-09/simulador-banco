//
// Created by Santiago Henao on 28/03/25.
//

#include "Banco.h"

Banco::Banco(const string &nombre): nombre(nombre) {
}

string Banco::get_nombre() const {
    return nombre;
}

int Banco::get_ultimo_id() {
    return ultimoId ++;
}

int Banco::get_ultimo_num_cuenta() {
    return ultimoNumCuenta ++;
}

bool Banco::existeCliente(int idCliente) const {
    for (const auto& cliente : clientes) {
        if (cliente.get_id() == idCliente) {
            return true;
        }
    }
    return false;
}

void Banco::agregarCliente(const string &nombre, const string &direccion) {
    int nuevoId = get_ultimo_id();
    clientes.emplace_back(nuevoId, nombre, direccion);
    cout << "Cliente " << nombre << " agregado con id #" << nuevoId << endl;
}

void Banco::agregarCuentaAhorro(int saldo, int idCliente, int tasaInteres) {
    if (idCliente) {
        int nuevaNumCuenta = get_ultimo_num_cuenta();
        cuentas.push_back(new cuentaAhorros(nuevaNumCuenta, saldo, idCliente, tasaInteres));
        cout << "Cuenta ahorro # " << nuevaNumCuenta << ", asociado con el id: " << idCliente << endl;
    } else {
        cout << "ERROR. No se encontró el ID de clientes" << endl;
    }
}

void Banco::agregarCuentaCorriente(int saldo, int idCliente, int limSobregiro) {
    if (idCliente) {
        int nuevaNumCuenta = get_ultimo_num_cuenta();
        cuentas.push_back(new cuentaCorriente(nuevaNumCuenta, saldo, idCliente, limSobregiro));
        cout << "Cuenta corriente # " << nuevaNumCuenta << ", asociado con el id: " << idCliente << endl;
    } else {
        cout << "ERROR. No se encontró el ID de clientes" << endl;
    }
}

void Banco::retirar(int numCuenta, int cantidad) {
    for (auto& cuenta : cuentas) {
        if (cuenta->get_numero_unico() == numCuenta) {
            if (cuenta->retirar(cantidad)) {
                cout << "Retiro exitoso en cuenta #" << numCuenta << endl;
            } else {
                cout << "Fallo en retiro de cuenta #" << numCuenta << endl;
            }
            return;
        }
    }
    cout << "Error: Cuenta #" << numCuenta << " no encontrada" << endl;
}

void Banco::sumar(int numCuenta, int cantidad) {
    for (auto& cuenta : cuentas) {
        if (cuenta->get_numero_unico() == numCuenta) {
            if (cuenta->sumar(cantidad)) {
                cout << "Deposito exitoso en cuenta #" << numCuenta << endl;
            } else {
                cout << "ERROR. Fallo en deposito de cuenta #" << numCuenta << endl;
            }
            return;
        }
    }
    cout << "\nError: Cuenta #" << numCuenta << " no encontrada" << endl;
}


void Banco::mostrarClientes() const{
    cout << "\nClientes" << endl;
    for (const auto& cliente : clientes) {
        cout << "Id: " << cliente.get_id() << ", Nombre: " << cliente.get_nombre()
        << ", Dirección: " << cliente.get_direccion() << endl;
    }
}

void Banco::mostrarCuentas() const {
    cout << "\nCuentas" << endl;
    for (const auto& cuenta : cuentas) {
        cuenta->mostrar();
    }
}

void Banco::totalCientes() const {
    cout << "\nTotal clientes: " << clientes.size() << endl;
}

void Banco::totalCuentas() const {
    cout << "\nTotal cuentas: " << cuentas.size() << endl;
}

void Banco::promedioCuentas() const {
    int sumaSaldo = 0;
    int promedioSaldo = 0;
    for (const auto& cuenta : cuentas) {
        sumaSaldo += cuenta->get_saldo();
    }
    promedioSaldo = sumaSaldo / cuentas.size();
    cout << "\nEl promedio del saldo de las cuentas es: " << promedioSaldo << endl;
}

void Banco::numCuentasAhorro() const {
    int cuentasAhorro = 0;
    for (const auto& cuenta : cuentas) {
        if (cuenta->get_tipo() == "Ahorro") {
            cuentasAhorro++;
        }
    }

    cout << "\nNumero de cuentas Ahorro: " << cuentasAhorro << endl;
}

void Banco::numCuentasCorriente() const {
    int cuentasCorriente = 0;
    for (const auto& cuenta : cuentas) {
        if (cuenta->get_tipo() == "Corriente") {
            cuentasCorriente++;
        }
    }
    cout << "\nNumero de cuentas corriente: " << cuentasCorriente << endl;
}

void Banco::aplicarTasasInteres() {
    int cuentasConInteres = 0;
    double saldoActual = 0, interes = 0, saldoInteres = 0;

    for (auto& cuenta : cuentas) {
        if (cuenta->get_tipo() == "Ahorro") {
            saldoActual = cuenta->get_saldo();
            interes = cuenta->get_tasa_interes();
            saldoInteres = saldoActual * (interes / 100.0);

            cuenta->sumar(saldoInteres);
            cuentasConInteres++;
        }
    }
    cout << "\nSe le aplico el interes a " << cuentasConInteres << " cuentas de ahorro correctamente." << endl;
}

void Banco::guardarJson(const string &nombreArchivo) const {
    json j;

    j["nombreBanco"] = nombreArchivo;

    json clientesJson;      // CLIENTES
    for (auto& cliente : clientes) {
        clientesJson.push_back(cliente.tojson());
    }
    j["clientes"] = clientesJson;


    json cuentasJson;       // CUENTAS
    for (auto& cuenta : cuentas) {
        cuentasJson.push_back(cuenta->tojson());
    }
    j["cuentas"] = cuentasJson;

    ofstream archivo(nombreArchivo);        // Se abre el archivo para escribir
    if (!archivo) {
        cerr << "Error al abrir " << nombreArchivo << endl; // Para mensaje de error y es más directo
        return;
    }
    archivo << j.dump(4);
    archivo.close();
    cout << "Datos guardados en " << nombreArchivo << endl;
}


void Banco::cargarJson(const string& nombreArchivo) {
    ifstream archivo(nombreArchivo);        // Se abre el archivo para lectura
    if (!archivo) {
        cerr << "\nError al abrir " << nombreArchivo << endl;
        return;
    }

    json j;
    archivo >> j;
    archivo.close();

    // Cargar clientes
    clientes.clear();
    for (auto& clienteJson : j["clientes"]) {
        Cliente cliente;
        cliente.fromJson(clienteJson);
        clientes.push_back(cliente);

        ultimoId = max(ultimoId, cliente.get_id() + 1);
    }

    // Cargar cuentas
    cuentas.clear();
    for (auto& cuentaJson : j["cuentas"]) {
        string tipo = cuentaJson["tipo"];
        Cuenta* cuenta;

        if (tipo == "Ahorro") {
            cuenta = new cuentaAhorros();
        } else {
            cuenta = new cuentaCorriente();
        }

        cuenta->fromJson(cuentaJson);
        cuentas.push_back(cuenta);
        ultimoNumCuenta = max(ultimoNumCuenta, cuenta->get_numero_unico() + 1);
    }
}