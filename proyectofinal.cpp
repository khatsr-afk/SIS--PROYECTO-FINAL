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
    return -1;
}

int buscarPosicionProducto(vector<Producto> &productos, int cod)
{
    for (int i = 0; i < productos.size(); i++)
    {
        if (productos[i].codigo == cod)
            return i;
    }
    return -1;
}

bool existeCodigoMaquina(vector<Maquina> &maquinas, int cod)
{
    return buscarPosicionMaquina(maquinas, cod) != -1;
}

bool existeCodigoProducto(vector<Producto> &productos, int cod)
{
    return buscarPosicionProducto(productos, cod) != -1;
}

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
        cout << "Ingrese el codigo del producto: ";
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
    Maquina m;
    m.codigo = leerCodigoMaquina(maquinas);
    cout << "Ingrese la ubicacion: ";
    cin >> ws;
    cin.getline(m.ubicacion, 50);
    cout << "Ingrese el estado (1: Funcionando, 2: Mantenimiento): ";
    cin >> m.estado;
    while (m.estado != 1 && m.estado != 2)
    {
        cout << "Estado incorrecto. Ingrese 1 o 2: ";
        cin >> m.estado;
    }
    maquinas.push_back(m);
    cout << "Maquina registrada correctamente" << endl;
}

void mostrarMaquinas(vector<Maquina> &maquinas)
{
    if (maquinas.size() == 0)
    {
        cout << "No hay maquinas registradas" << endl;
        return;
    }
    for (int i = 0; i < maquinas.size(); i++)
    {
        cout << "Codigo: " << maquinas[i].codigo << endl;
        cout << "Ubicacion: " << maquinas[i].ubicacion << endl;
        cout << "Estado: " << ESTADOS_MAQUINA[maquinas[i].estado - 1] << endl;
    }
}

void buscarMaquina(vector<Maquina> &maquinas)
{
    int cod;
    cout << "Ingrese el codigo de la maquina que busca: ";
    cin >> cod;
    int posic = buscarPosicionMaquina(maquinas, cod);
    if (posic == -1)
    {
        cout << "Maquina no encontrada" << endl;
        return;
    }
    cout << "-----DATOS DE LA MAQUINA-----" << endl;
    cout << "Codigo: " << maquinas[posic].codigo << endl;
    cout << "Ubicacion: " << maquinas[posic].ubicacion << endl;
    cout << "Estado: " << ESTADOS_MAQUINA[maquinas[posic].estado - 1] << endl;
}

void actualizarEstadoMaquina(vector<Maquina> &maquinas)
{
    int cod;
    cout << "Ingrese el codigo de la maquina: ";
    cin >> cod;
    int posic = buscarPosicionMaquina(maquinas, cod);
    if (posic == -1)
    {
        cout << "Maquina no encontrada" << endl;
        return;
    }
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
    Producto p;
    p.codigo = leerCodigoProducto(productos);
    cout << "Ingrese el codigo de la maquina: ";
    cin >> p.codigoMaquina;
    while (buscarPosicionMaquina(maquinas, p.codigoMaquina) == -1)
    {
        cout << "No existe esa maquina. Ingrese otro codigo: ";
        cin >> p.codigoMaquina;
    }
    cout << "Ingrese el nombre del producto: ";
    cin >> ws;
    cin.getline(p.nombre, 30);
    cout << "Ingrese el precio: ";
    cin >> p.precio;
    cout << "Ingrese el stock: ";
    cin >> p.stock;
    productos.push_back(p);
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
    cout << "Codigo | Maquina | Nombre | Precio(Bs) | Stock" << endl;
    for (int i = 0; i < productos.size(); i++)
    {
        cout << productos[i].codigo << " | "
             << productos[i].codigoMaquina << " | "
             << productos[i].nombre << " | Bs. "
             << productos[i].precio << " | "
             << productos[i].stock << endl;
    }
}

// REPONER STOCK

void reponerStock(vector<Producto> &productos)
{
    int cod;
    int cantidad;
    cout << "Ingrese el codigo del producto: ";
    cin >> cod;
    int posic = buscarPosicionProducto(productos, cod);
    if (posic == -1)
    {
        cout << "Producto no encontrado" << endl;
        return;
    }
    cout << "Stock actual: " << productos[posic].stock << endl;
    cout << "Ingrese la cantidad a reponer: ";
    cin >> cantidad;
    if (cantidad <= 0)
    {
        cout << "Cantidad incorrecta" << endl;
        return;
    }
    productos[posic].stock += cantidad;
    cout << "Stock actualizado: " << productos[posic].stock << endl;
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

void mostrarValorStockMaquina(vector<Maquina> &maquinas,
                              vector<Producto> &productos,
                              int codMaquina)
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
    int cod;
    cout << "Ingrese el codigo del producto a eliminar: ";
    cin >> cod;
    int posic = buscarPosicionProducto(productos, cod);
    if (posic == -1)
    {
        cout << "Producto no encontrado" << endl;
        return;
    }
    productos.erase(productos.begin() + posic);
    cout << "Producto eliminado" << endl;
}

int main()
{
    vector<Maquina> maquinas;
    vector<Producto> productos;
}