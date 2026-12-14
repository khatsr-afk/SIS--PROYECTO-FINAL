#include <iostream>
#include <vector>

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

struct Incidencia
{
    int codigoIncidencia;
    int codigoMaquina;
    char descripcion[100];
    int atendida;
};

// registro.cpp
void ingresarMaquina(vector<Maquina> &maquinas);
void mostrarMaquinas(vector<Maquina> &maquinas);
void buscarMaquina(vector<Maquina> &maquinas);
void actualizarEstadoMaquina(vector<Maquina> &maquinas);
void ingresarProducto(vector<Producto> &productos, vector<Maquina> &maquinas);
void mostrarProductos(vector<Producto> &productos);
void reponerStock(vector<Producto> &productos);
void mostrarValorStockMaquina(vector<Maquina> &maquinas, vector<Producto> &productos, int codMaquina);
void eliminarProducto(vector<Producto> &productos);

// incidencias.cpp
void gestionarIncidencia(vector<Incidencia> &incidencias, vector<Maquina> &maquinas);
void mostrarReporteIncidenciasPendientes(vector<Incidencia> &incidencias, vector<Maquina> &maquinas);

int main()
{
    vector<Maquina> maquinas;
    vector<Producto> productos;
    vector<Incidencia> incidencias;

    int opcion = -1;

    while (opcion != 0)
    {
        cout << "\n========== MENU PRINCIPAL ==========" << endl;
        cout << "1. Ingresar maquina" << endl;
        cout << "2. Mostrar maquinas" << endl;
        cout << "3. Buscar maquina" << endl;
        cout << "4. Actualizar estado de maquina (manual)" << endl;
        cout << "5. Ingresar producto" << endl;
        cout << "6. Mostrar productos" << endl;
        cout << "7. Reponer stock" << endl;
        cout << "8. Valor de stock por maquina" << endl;
        cout << "9. Eliminar producto" << endl;
        cout << "10. Gestionar incidencias" << endl;
        cout << "11. Reporte de incidencias pendientes" << endl;
        cout << "0. Salir" << endl;
        cout << "Seleccione una opcion: ";

        if (!(cin >> opcion))
        {
            cout << "Entrada invalida. Ingrese un numero." << endl;
            cin.clear();
            cin.ignore(1000, '\n');
            opcion = -1;
            continue;
        }
        cin.ignore(1000, '\n');

        switch (opcion)
        {
            case 1:
                ingresarMaquina(maquinas);
                break;
            case 2:
                mostrarMaquinas(maquinas);
                break;
            case 3:
                buscarMaquina(maquinas);
                break;
            case 4:
                actualizarEstadoMaquina(maquinas);
                break;
            case 5:
                ingresarProducto(productos, maquinas);
                break;
            case 6:
                mostrarProductos(productos);
                break;
            case 7:
                reponerStock(productos);
                break;
            case 8:
            {
                int codMaq;
                cout << "Ingrese el codigo de la maquina: ";
                cin >> codMaq;
                mostrarValorStockMaquina(maquinas, productos, codMaq);
                break;
            }
            case 9:
                eliminarProducto(productos);
                break;
            case 10:
                gestionarIncidencia(incidencias, maquinas);
                break;
            case 11:
                mostrarReporteIncidenciasPendientes(incidencias, maquinas);
                break;
            case 0:
                cout << "Saliendo del programa..." << endl;
                break;
            default:
                cout << "Opcion no valida." << endl;
                break;
        }
    }

    return 0;
}