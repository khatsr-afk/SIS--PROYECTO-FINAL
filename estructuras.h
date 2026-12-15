#pragma once

#include <vector>

struct Maquina
{
    int codigo;
    char ubicacion[50];
    int estado;
    int nueva;
};

struct Producto
{
    int codigo;
    int codigoMaquina;
    char nombre[30];
    float precio;
    int stock;
    int nuevo;
};

struct Incidencia
{
    int codigoIncidencia;
    int codigoMaquina;
    char descripcion[100];
    int atendida;
};

//registro.cpp
void ingresarMaquina(std::vector<Maquina> &maquinas);
void mostrarMaquinas(const std::vector<Maquina> &maquinas);
void buscarMaquina(const std::vector<Maquina> &maquinas);
void actualizarEstadoMaquina(std::vector<Maquina> &maquinas);
void ingresarProducto(std::vector<Producto> &productos, const std::vector<Maquina> &maquinas);
void mostrarProductos(const std::vector<Producto> &productos);
void reponerStock(std::vector<Producto> &productos);
void mostrarValorStockMaquina(const std::vector<Maquina> &maquinas, const std::vector<Producto> &productos, int codMaquina);
void eliminarProducto(std::vector<Producto> &productos);

void guardarMaquinas(const std::vector<Maquina> &maquinas);
void cargarMaquinas(std::vector<Maquina> &maquinas);
void guardarProductos(const std::vector<Producto> &productos);
void cargarProductos(std::vector<Producto> &productos);

//incidencias.cpp
void gestionarIncidencia(std::vector<Incidencia> &incidencias, std::vector<Maquina> &maquinas);
void mostrarIncidenciasPendientes(const std::vector<Incidencia> &incidencias, const std::vector<Maquina> &maquinas);

void guardarIncidencia(const std::vector<Incidencia> &incidencias);
void cargarIncidencias(std::vector<Incidencia> &incidencias);