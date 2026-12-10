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