#include <iostream>
#include <vector>
#include "estructuras.h"

using namespace std;

void guardarBinario(const vector<Maquina> &maquinas, const vector<Producto> &productos, const vector<Incidencia> &incidencias)
{
    guardarMaquinas(maquinas);
    guardarProductos(productos);
    guardarIncidencia(incidencias);
}

int main()
{
    vector<Maquina> maquinas;
    vector<Producto> productos;
    vector<Incidencia> incidencias;

    cargarMaquinas(maquinas);
    cargarProductos(productos);
    cargarIncidencias(incidencias);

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

        if ((!(cin >> opcion)))
        {
            cout << "Entrada invalida. Ingrese un numero" << endl;
            cin.clear();
            cin.ignore(10000, '\n');
            opcion = -1;
            continue;
        }
        cin.ignore(10000, '\n');

        switch (opcion)
        {
            case 1:
                ingresarMaquina(maquinas);
                guardarMaquinas(maquinas);
                break;
            case 2:
                mostrarMaquinas(maquinas);
                break;
            case 3:
                buscarMaquina(maquinas);
                break;
            case 4:
                actualizarEstadoMaquina(maquinas);
                guardarMaquinas(maquinas);
                break;
            case 5:
                ingresarProducto(productos, maquinas);
                guardarProductos(productos);
                break;
            case 6:
                mostrarProductos(productos);
                break;
            case 7:
                reponerStock(productos);
                guardarProductos(productos);
                break;
            case 8:
            {
                int codMaq = 0;
                cout << "Ingrese el codigo de la maquina: ";
                if (!(cin >> codMaq))
                {
                    cout << "Entrada invalida. Ingrese un numero." << endl;
                    cin.clear();
                    cin.ignore(10000, '\n');
                    break;
                }
                cin.ignore(10000, '\n');
                mostrarValorStockMaquina(maquinas, productos, codMaq);
                break;
            }
            case 9:
                eliminarProducto(productos);
                guardarProductos(productos);
                break;
            case 10:
                gestionarIncidencia(incidencias, maquinas);
                guardarMaquinas(maquinas);
                guardarIncidencia(incidencias);
                break;
            case 11:
                mostrarIncidenciasPendientes(incidencias, maquinas);
                break;
            case 0:
                guardarBinario(maquinas, productos, incidencias);
                cout << "Datos guardados. Saliendo del programa..." << endl;
                break;
            default:
                cout << "Opcion no valida. Ingrese un numero entre 0 y 11" << endl;
                break;
        }
    }

    return 0;
}