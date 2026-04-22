#include <iostream>
#include <sstream>

#include "Banco.h"

using namespace std;

// string leerLinea(const string& mensaje) {
//     string entrada;
//     cout << mensaje;
//     getline(cin >> ws, entrada);  // ws elimina espacios/tabs iniciales
//     return entrada;
// }

void menu() {
    cout << "\n-------------------------------" << endl;
    cout << "MENU BANCO JAVERIANO" << endl;
    cout << "1) MANTENIMIENTO DE CLIENTES" << endl;
    cout << "   1.1) Agregar Cliente" << endl;
    cout << "   1.2) Listar Clientes" << endl;
    cout << "2) MANTENIMIENTO DE CUENTAS" << endl;
    cout << "   2.1) Agregar Cuenta" << endl;
    cout << "   2.2) Listar Cuentas" << endl;
    cout << "   2.3) Retirar cantidad" << endl;
    cout << "   2.4) Depositar cantidad" << endl;
    cout << "3) ESTADISTICAS" << endl;
    cout << "   3.1) Total de Clientes" << endl;
    cout << "   3.2) Total de Cuentas" << endl;
    cout << "   3.3) Promedio del Saldo de las Cuentas" << endl;
    cout << "   3.4) Numero de Cuentas de Ahorro" << endl;
    cout << "   3.5) Numero de Cuentas Corrientes" << endl;
    cout << "4) OPERACIONES FINANCIERAS" << endl;
    cout << "   4.1) Aplicar Tasa de Interes a Cuentas de Ahorro" << endl;
    cout << "5) SALIR" << endl;
    cout << "   5.1) Guardar los datos en BancoJaveriano.json y cerrar el programa" << endl;
    cout << "\nSeleccione una opcion (1/2/3/4/5): ";
}


void submenu1(Banco& banco) {
    int subcomando;

    while (true) {
        cout << "\nMANTENIMIENTO DE CLIENTES" << endl;
        cout << "   1.1) Agregar Cliente" << endl;
        cout << "   1.2) Listar Clientes" << endl;
        cout << "Seleccione una opción (1/2): ";
        cin >> subcomando;

        switch (subcomando) {
            case 1: {
                string nombre, direccion;
                cout << "Ingresa el nombre del cliente: ";
                getline(cin >> ws, nombre);     // ws = whitespaces, esto elimina lso saltos de linea que esataban antes
                cout << "Ingresa la dirección del cliente: ";
                getline(cin >> ws, direccion);
                banco.agregarCliente(nombre, direccion);
                break;
            }
            case 2: {
                banco.mostrarClientes();
                break;
            }
        }
        break;
    }
}

void submenu2(Banco& banco) {
    int subcomando;

    while (true) {
        cout << "\nMANTENIMIENTO DE CUENTAS" << endl;
        cout << "   2.1) Agregar Cuenta" << endl;
        cout << "   2.2) Listar Cuentas" << endl;
        cout << "   2.3) Retirar cantidad" << endl;
        cout << "   2.4) Depositar cantidad" << endl;
        cout << "Seleccione una opción (1/2/3/4): ";
        cin >> subcomando;

        switch (subcomando) {
            case 1: {
                int idCliente, saldo;
                string tipo, direccion;
                while (true) {
                    banco.mostrarClientes();
                    cout << "\nIngresa el id del cliente: ";
                    cin >> idCliente;
                    if (banco.existeCliente(idCliente)) {
                        break;
                    }
                    cout << "#" << idCliente << " NO existe\n";
                }

                cout << "Ingresa el saldo de la cuenta: ";
                cin >> saldo;

                while (true) {
                    cout << "Ingresa el tipo de cuenta (a: Ahorro / c: Corriente): ";
                    cin >> tipo;
                    if (tipo == "a" || tipo == "c") {
                        break;
                    }
                    cout << "Comando no valido.\n";
                }

                if (tipo == "a") {
                    int tasaInteres;
                    cout << "Ingrese la tasa de interes (%): ";
                    cin >> tasaInteres;
                    banco.agregarCuentaAhorro(saldo, idCliente, tasaInteres);
                } else {
                    int limiteSobregiro;
                    cout << "Ingrese el límite de sobregiro: ";
                    cin >> limiteSobregiro;
                    banco.agregarCuentaCorriente(saldo, idCliente, limiteSobregiro);
                }
                cout << "\nCuenta agregada exitosamente!\n";
                break;
            }
            case 2: {
                banco.mostrarCuentas();
                break;
            }
            case 3: {
                int numCuenta, cantidad;
                banco.mostrarCuentas();
                cout << "\nIngresa el numero de la cuenta: ";
                cin >> numCuenta;
                cout << "Ingrese cantidad a retirar: ";
                cin >> cantidad;
                banco.retirar(numCuenta, cantidad);
                break;
            }
            case 4: {
                int numCuenta, cantidad;
                banco.mostrarCuentas();
                cout << "\nIngresa el numero de la cuenta: ";
                cin >> numCuenta;
                cout << "Ingresa la cantidad a depositar: ";
                cin >> cantidad;

                banco.sumar(numCuenta, cantidad);
                break;
            }
        }
        break;
    }
}

void submenu3(Banco& banco) {
    int subcomando;
    while (true) {
        cout << "\nESTADISTICAS" << endl;
        cout << "   3.1) Total de Clientes" << endl;
        cout << "   3.2) Total de Cuentas" << endl;
        cout << "   3.3) Promedio del Saldo de las Cuentas" << endl;
        cout << "   3.4) Numero de Cuentas de Ahorro" << endl;
        cout << "   3.5) Numero de Cuentas Corrientes" << endl;
        cout << "Seleccione una opción (1/2/3/4/5): ";
        cin >> subcomando;

        switch (subcomando) {
            case 1: {
                banco.totalCientes();
                break;
            }
            case 2: {
                banco.totalCuentas();
                break;
            }
            case 3: {
                banco.promedioCuentas();
                break;
            }
            case 4: {
                banco.numCuentasAhorro();
                break;
            }
            case 5: {
                banco.numCuentasCorriente();
                break;
            }
        }
        break;
    }
}

int main() {
    Banco banco("../Banco Javeriano");

    cout << "Cargando archivo BancoJaveriano.json...." << endl;
    banco.cargarJson("../BancoJaveriano.json");
    cout << "Datos cargados correctamente" << endl;

    int comando;

    while (true) {
        menu();
        cin >> comando;

        switch (comando) {
            case 1: {
                submenu1(banco);
                break;
            }
            case 2: {
                submenu2(banco);
                break;
            }
            case 3: {
                submenu3(banco);
                break;
            }
            case 4: {
                banco.aplicarTasasInteres();
                break;
            }
            case 5: {
                banco.guardarJson("../BancoJaveriano.json");
                return 0;
            }
        }
    }
}