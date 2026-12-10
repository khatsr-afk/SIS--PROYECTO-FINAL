/*1. Registrar maquina si
  2. Listar maquinas si
  3. Buscar maquina si
  4. Modificar estado de maquina
  5. Registrar producto si
  6. Listar productos y reponer stock 1si
  7. Eliminar producto si
  9. Calcular valor de stock por maquina*/

#include <iostream>
#include <vector>
#include <cstring>
using namespace std;

struct Maquina
{
    int codigo;
    char ubicacion[50];
    int estado; // 1. En servicio, 2.Fuera de servicio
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

/////////////////////////////////////////

int leerCodigoMaquina(vector<Maquina> &maquinas)
{
    int cod;
    int repe = 1;

    while (repe == 1)
    {
        cout << "Ingrese el codigo de la maquina: ";
        cin >> cod;
        repe = 0;

        for (int i = 0; i < maquinas.size(); i++)
        {
            if (maquinas[i].codigo == cod)
            {
                cout << "Ese codigo ya existe" << endl;
                repe = 1;
            }
        }
    }
    return cod;
}

int leerCodigoProducto(vector<Producto> &productos)
{
    int cod;
    int repe = 1;

    while (repe == 1)
    {
        cout << "Ingrese el codigo del producto: " << endl;
        cin >> cod;
        repe = 0;

        for (int i = 0; i < productos.size(); i++)
        {
            if (productos[i].codigo == cod)
            {
                cout << "Ese codigo ya existe" << endl;
                repe = 1;
            }
        }
    }
    return cod;
}

void ingresarMaquina(vector<Maquina> &maquinas)
{
    cout << "Ingrese la ubicacion: ";
    cin.getline(maquinas.ubicacion, 50);
    cout << "Ingrese el estado (1: Funcionando, 2: Mantenimiento): " << endl;
    cin >> maquinas.estado;
    while (maquinas.estado != 1 && maquinas.estado != 2)
    {
        cout << "Estado incorrecto. Ingrese 1 o 2: ";
        cin >> maquinas.estado;
    }
    maquinas.push_back();
    cout << "Maquina registrada correctamente" << endl;
}

void mostrarMaquinas(vector<Maquina> &maquinas)
{
    for (int i = 0; i < maquinas.size(); i++)
    {
        cout << "Codigo: " << maquinas[i].codigo << endl;
        cout << "Ubicacion: " << maquinas[i].ubicacion << endl;
        cout << "Estado: " << maquinas[i].estado << endl;
    }
}

void buscarMaquina(vector<Maquina> &maquinas)
{
    int cod = leerCodigoMaquina(maquinas);
    int posic = buscarPosicionMaquina(maquinas, cod);
    if (posic == -1)
    {
        cout << "Maquina no encontrada" << endl;
        return;
    }
    cout << "-----DATOS DE LA MAQUINA-----" << endl;
    cout << "Codigo: " << maquinas[posic].codigo << endl;
    cout << "Ubicacion: " << maquinas[posic].ubicacion << endl;
    cout << "Estado: ";
    if (maquinas[posic].estado == 1)
    {
        cout << "Funcionando" << endl;
    }
    else
    {
        cout << "Mantenimiento" << endl;
    }
}

void actualizarEstadoMaquina(vector<Maquina> &maquinas)
{
    int cod = leerCodigoMaquina(maquinas);
    int posic = buscarPosicionMaquina(maquinas, cod);
    cout << "Ingrese el nuevo estado (1: Funcionando, 2: Mantenimiento): ";
    cin >> maquinas[posic].estado;
    while (maquinas[posic].estado != 1 && maquinas[posic].estado != 2)
    {
        cout << "Estado incorrecto. Ingrese 1 o 2: ";
        cin >> maquinas[posic].estado;
    }
    cout << "Estado actualizado" << endl;
}

void ingresarProducto(vector<Producto> &productos, vector<Maquina> &maquinas)
{
    cout << "Ingrese el codigo de la maquina: ";
    cin >> productos.nuevo;
    while (buscarPosicionMaquina(maquinas, productos.nuevo) == -1)
    {
        cout << "No existe esa maquina. Ingrese otro codigo: ";
        cin >> productos.nuevo;
    }
    cout << "Ingrese el nombre del producto: ";
    cin.getline(productos.nombre, 30);
    cout << "Ingrese el precio: ";
    cin >> productos.precio;
    cout << "Ingrese el stock: ";
    cin >> productos.stock;
    productos.push_back();
    cout << "Producto registrado" << endl;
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

void eliminarProducto(vector<Producto> &productos)
{
    int cod = leerCodigoProducto(productos);
    int posic = buscarPosicionProducto(productos, cod);
    productos.erase(productos.begin() + posic);
    cout << "Producto eliminado" << endl;
}