#ifndef INCIDENCIAS_H
#define INCIDENCIAS_H

#include <vector>

using namespace std;

struct Maquina {
    int codigo;
    char ubicacion[50];
    int estado; 
};

struct Incidencia {
    int codigoIncidencia;
    int codigoMaquina;
    char descripcion[100];
    int atendida; 
};

extern vector<Maquina> maquinas;
extern vector<Incidencia> incidencias;

int buscarPosicionIncidencia(int codigo);
bool existeCodigoIncidencia(int codigo);
int contarIncidenciasPendientes(int codigoMaquina);
bool requiereMantenimiento(int pendientes);

int leerCodigo();
Incidencia ingresarIncidencia();
void registrarIncidencia(Incidencia nuevaIncidencia);
void actualizarEstadoMaquina(int codigoMaquina, int nuevoEstado);
void atenderIncidencia(int codigoIncidencia);
void mostrarIncidencias();
void mostrarReporteIncidenciasPendientes();
void gestionarIncidencia();

#endif