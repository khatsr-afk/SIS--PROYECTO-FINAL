#include "incidencias.h"
#include <iostream>
#include <cstring>
#include <limits>

using namespace std;

int buscarPosicionIncidencia(int codigo) {
    for (int i = 0; i < static_cast<int>(incidencias.size()); i++) {
        if (incidencias[i].codigoIncidencia == codigo) {
            return i;
        }
    }
    return -1;
}

bool existeCodigoIncidencia(int codigo) {
    return buscarPosicionIncidencia(codigo) != -1;
}

int contarIncidenciasPendientes(int codigoMaquina) {
    int pendientes = 0;
    for (int i = 0; i < static_cast<int>(incidencias.size()); i++) {
        if (incidencias[i].codigoMaquina == codigoMaquina && incidencias[i].atendida == 0) {
            pendientes++;
        }
    }
    return pendientes;
}

bool requiereMantenimiento(int pendientes) {
    return pendientes > 0;
}

static bool existeMaquinaPorCodigo(int codigoMaquina) {
    for (int i = 0; i < static_cast<int>(maquinas.size()); i++) {
        if (maquinas[i].codigo == codigoMaquina) {
            return true;
        }
    }
    return false;
}

int leerCodigo() {
    int codigo = 0;
    while (true) {
        cout << "Ingrese codigo entero positivo: ";
        if (cin >> codigo && codigo > 0) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return codigo;
        }
        cout << "Entrada invalida. Debe ingresar un numero entero mayor a 0.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

Incidencia ingresarIncidencia() {
    Incidencia nueva;
    nueva.atendida = 0;

    while (true) {
        cout << "--- Codigo de incidencia ---\n";
        int cod = leerCodigo();
        if (!existeCodigoIncidencia(cod)) {
            nueva.codigoIncidencia = cod;
            break;
        }
        cout << "Ya existe una incidencia con ese codigo. Intente con otro.\n";
    }

    while (true) {
        cout << "--- Codigo de maquina afectada ---\n";
        int codMaq = leerCodigo();
        if (existeMaquinaPorCodigo(codMaq)) {
            nueva.codigoMaquina = codMaq;
            break;
        }
        cout << "La maquina ingresada no existe en el registro. Intente nuevamente.\n";
    }

    while (true) {
        cout << "Ingrese descripcion de la falla: ";
        cin.getline(nueva.descripcion, sizeof(nueva.descripcion));
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        if (strlen(nueva.descripcion) > 0) {
            break;
        }
        cout << "La descripcion no puede estar vacia.\n";
    }

    return nueva;
}

void actualizarEstadoMaquina(int codigoMaquina, int nuevoEstado) {
    if (nuevoEstado != 1 && nuevoEstado != 2) {
        return;
    }
    for (int i = 0; i < static_cast<int>(maquinas.size()); i++) {
        if (maquinas[i].codigo == codigoMaquina) {
            maquinas[i].estado = nuevoEstado;
            break;
        }
    }
}

void registrarIncidencia(Incidencia nuevaIncidencia) {
    nuevaIncidencia.atendida = 0;
    incidencias.push_back(nuevaIncidencia);

    actualizarEstadoMaquina(nuevaIncidencia.codigoMaquina, 2);

    cout << "\n[ALERTA] Incidencia #" << nuevaIncidencia.codigoIncidencia
         << " registrada en la maquina #" << nuevaIncidencia.codigoMaquina
         << ". El estado de la maquina cambio automaticamente a FUERA DE SERVICIO (2).\n";
}