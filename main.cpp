#include <iostream>
#include <vector>
#include "estructuras.h"

using namespace std;

void cargarArchivos(vector<Maquina> &maquinas, vector<Producto> &productos, vector<Incidencia> &incidencias){
    cargarMaquinas(maquinas);
    cargarProductos(productos);
    cargarIncidencias(incidencias);
}

void guardarArchivos(const vector<Maquina> &maquinas, const vector<Producto> &productos, const vector<Incidencia> &incidencias){
    guardarMaquinas(maquinas);
    guardarProductos(productos);
    guardarIncidencia(incidencias);
}

void ejecutarMenu(vector<Maquina> &maquinas, vector<Producto> &productos, vector<Incidencia> &incidencias){
    int opcion = -1;

    while (opcion != 0){
        cout << "\n========== MENU PRINCIPAL ==========" << endl;
        cout << "1. Registrar maquina" << endl;
        cout << "2. Listar maquinas" << endl;
        cout << "3. Buscar maquina" << endl;
        cout << "4. Modificar estado de maquina" << endl;
        cout << "5. Registrar producto" << endl;
        cout << "6. Listar productos y reponer stock" << endl;
        cout << "7. Eliminar producto" << endl;
        cout << "8. Registrar y atender incidencias" << endl;
        cout << "9. Calcular valor de stock por maquina" << endl;
        cout << "10. Reportar maquinas con incidencias pendientes" << endl;
        cout << "0. Salir" << endl;
        cout << "Seleccione una opcion: ";

        if (!(cin >> opcion)){
            cout << "Entrada invalida. Ingrese un numero" << endl;
            cin.clear();
            cin.ignore(10000, '\n');
            opcion = -1;
            continue;
        }
        cin.ignore(10000, '\n');

        switch (opcion){
            case 1:
                ingresarMaquina(maquinas);
                guardarMaquinas(maquinas);
                break;
            case 2:
                mostrarMaquinas(maquinas);
                break;
            case 3:{
                int cod = leerEnteroPositivo("Ingrese el codigo de la maquina que busca: ");
                buscarMaquina(maquinas, cod);
                break;
            }
            case 4:{
                int cod = leerEnteroPositivo("Ingrese el codigo de la maquina: ");
                int nuevoEstado = leerEstadoMaquina();
                actualizarEstadoMaquina(maquinas, cod, nuevoEstado);
                guardarMaquinas(maquinas);
                break;
            }
            case 5:
                ingresarProducto(productos, maquinas);
                guardarProductos(productos);
                break;
            case 6:{
                mostrarProductos(productos);
                int codProd = leerEnteroPositivo("Ingrese el codigo del producto: ");
                int cantidad = leerEnteroPositivo("Ingrese la cantidad a reponer: ");
                reponerStock(productos, codProd, cantidad);
                guardarProductos(productos);
                break;
            }
            case 7:{
                int codProd = leerEnteroPositivo("Ingrese el codigo del producto a eliminar: ");
                eliminarProducto(productos, codProd);
                guardarProductos(productos);
                break;
            }
            case 8:
                gestionarIncidencia(incidencias, maquinas);
                guardarMaquinas(maquinas);
                guardarIncidencia(incidencias);
                break;
            case 9:{
                int codMaq = leerEnteroPositivo("Ingrese el codigo de la maquina: ");
                mostrarValorStockMaquina(maquinas, productos, codMaq);
                break;
            }
            case 10:
                mostrarIncidenciasPendientes(incidencias, maquinas);
                break;
            case 0:
                cout << "Guardando datos y saliendo del programa..." << endl;
                break;
            default:
                cout << "Opcion no valida. Ingrese un numero entre 0 y 10" << endl;
                break;
        }
    }
}

int main(){
    vector<Maquina> maquinas;
    vector<Producto> productos;
    vector<Incidencia> incidencias;

    cargarArchivos(maquinas, productos, incidencias);
    ejecutarMenu(maquinas, productos, incidencias);
    guardarArchivos(maquinas, productos, incidencias);

    return 0;
}