#pragma once

#include <iostream>
#include <vector>
#include <cstring>

using namespace std;

const char ESTADOS_MAQUINA[2][20] = {"Operativa", "Fuera de servicio"};

struct Maquina
{
    int codigo;
    char ubicacion[50];
    int estado;
};

struct Producto
{
    int codigo;
    int codigoMaquina;
    char nombre[30];
    float precio;
    int stock;
};

struct Incidencia
{
    int codigoIncidencia;
    int codigoMaquina;
    char descripcion[100];
    int atendida;
};

void cargarArchivos(vector<Maquina> &maquinas, vector<Producto> &productos, vector<Incidencia> &incidencias);
void guardarArchivos(const vector<Maquina> &maquinas, const vector<Producto> &productos, const vector<Incidencia> &incidencias);
void ejecutarMenu(vector<Maquina> &maquinas, vector<Producto> &productos, vector<Incidencia> &incidencias);

//REGISTRO
void cargarMaquinas(vector<Maquina> &maquinas);
void guardarMaquinas(const vector<Maquina> &maquinas);
void cargarProductos(vector<Producto> &productos);
void guardarProductos(const vector<Producto> &productos);

int leerEnteroPositivo(const char *mensaje);
int leerEstadoMaquina();

void ingresarMaquina(vector<Maquina> &maquinas);
void mostrarMaquinas(const vector<Maquina> &maquinas);
void buscarMaquina(const vector<Maquina> &maquinas, int codigoMaquina);
void actualizarEstadoMaquina(vector<Maquina> &maquinas, int codigoMaquina, int nuevoEstado);

void ingresarProducto(vector<Producto> &productos, const vector<Maquina> &maquinas);
void mostrarProductos(const vector<Producto> &productos);
void reponerStock(vector<Producto> &productos, int codigoProducto, int cantidad);
void consultarReposicionStock(vector<Producto> &productos);
void eliminarProducto(vector<Producto> &productos, int codigoProducto);

float calcularValorStockMaquina(const vector<Producto> &productos, int codigoMaquina);
void mostrarValorStockMaquina(const vector<Maquina> &maquinas, const vector<Producto> &productos, int codigoMaquina);

//INCIDENCIAS
void cargarIncidencias(vector<Incidencia> &incidencias);
void guardarIncidencia(const vector<Incidencia> &incidencias);

int buscarPosicion(const vector<Incidencia> &incidencias, int codigo);
int contarPendientes(const vector<Incidencia> &incidencias, int codigoMaquina);
void cambiarEstadoMaquina(vector<Maquina> &maquinas, int codigoMaquina, int nuevoEstado);

void registrarIncidencia(vector<Incidencia> &incidencias, vector<Maquina> &maquinas);
void atenderIncidencia(vector<Incidencia> &incidencias, vector<Maquina> &maquinas);
void mostrarIncidencias(const vector<Incidencia> &incidencias);
void mostrarIncidenciasPendientes(const vector<Incidencia> &incidencias, const vector<Maquina> &maquinas);
void gestionarIncidencia(vector<Incidencia> &incidencias, vector<Maquina> &maquinas);