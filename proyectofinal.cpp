/*1. Registrar maquina
  2. Listar maquinas
  3. Buscar maquina
  4. Modificar estado de maquina
  5. Registrar producto
  6. Listar productos y reponer stock
  7. Eliminar producto
  9. Calcular valor de stock por maquina*/

#include <iostream>
#include <vector>
#include <cstring>
#include <limits>
using namespace std;

struct Maquina
{
    int codigo;
    char ubicacion[50];
    int estado; // 1. En servicio, 2.Fuera de servicio
};

struct Producto
{
    int codigo;
    int codigoMaquina;
    char nombre[30];
    float precio;
    int stock;
};
// renombrando
const char ESTADOS_MAQUINA[2][20] = {
    "Operativa",
    "Fuera de servicio"};

int buscarPosicionMaquina(vector<Maquina> &maquinas, int cod)
{
    for (int i = 0; i < maquinas.size(); i++)
    {
        if (maquinas[i].codigo == cod)
            return i;
    }
}

int buscarPosicionProducto(vector<Producto> &productos, int cod)
{
    for (int i = 0; i < productos.size(); i++)
    {
        if (productos[i].codigo == cod)
        {
            return i;
        }
    }
}

bool existeCodigoMaquina(vector<Maquina> &maquinas, int cod)
{
    return buscarPosicionMaquina(maquinas, cod) != -1;
}

bool existeCodigoProducto(vector<Producto> &productos, int cod)
{
    return buscarPosicionProducto(productos, cod) != -1;
}

void buscarMaquina(vector<Maquina> &maquinas, int codMaquina)
{
    int posicion = buscarPosicionMaquina(maquinas, codMaquina);
    if (posicion == -1)
    {
        cout << "Maquina no encontrada" << endl;
        return;
    }

    cout << "-----DATOS DE LA MAQUINA-----" << endl;
    cout << "Codigo: " << maquinas[posicion].codigo << endl;
    cout << "Ubicacion: " << maquinas[posicion].ubicacion << endl;
    cout << "Estado: "
         << ESTADOS_MAQUINA[maquinas[posicion].estado - 1] << endl;
}

void mostrarProductos(vector<Producto> &productos)
{
    if (productos.size() == 0)
    {
        cout << "No hay productos registrados" << endl;
        return;
    }

    cout << "========== LISTA DE PRODUCTOS ==========" << endl;
    cout << "Codigo | Maquina | Nombre | Precio(Bs)| Stock" << endl;

    for (int i = 0; i < productos.size(); i++)
    {
        cout << productos[i].codigo << " | "
             << productos[i].codigoMaquina << " | "
             << productos[i].nombre << " | Bs. "
             << productos[i].precio << " | "
             << productos[i].stock << endl;
    }
}

float calcularValorStockMaquina(vector<Producto> &productos, int codMaquina)
{
    float total = 0;
    for (int i = 0; i < productos.size(); i++)
    {
        if (productos[i].codigoMaquina == codMaquina)
        {
            total += productos[i].precio * productos[i].stock;
        }
    }
    return total;
}

void mostrarValorStockMaquina(vector<Maquina> &maquinas, vector<Producto> &productos, int codMaquina)
{
    if (!existeCodigoMaquina(maquinas, codMaquina))
    {
        cout << "Maquina no encontrada." << endl;
        return;
    }
    float valor = calcularValorStockMaquina(productos, codMaquina);
    cout << "Valor total del stock de la maquina "
         << codMaquina << ": Bs. " << valor << endl;
}
