#include <iostream>
#include <vector>
#include <cstring>
#include <fstream>
#include <iomanip>
#include "estructuras.h"

using namespace std;

const char ARCHIVO_MAQUINAS[] = "maquinas.dat";
const char ARCHIVO_PRODUCTOS[] = "productos.dat";

void cargarMaquinas(vector<Maquina> &maquinas){
    ifstream archivo(ARCHIVO_MAQUINAS, ios::binary);
    if (!archivo){
        return; 
    }
    maquinas.clear(); 
    Maquina m;
    while (archivo.read(reinterpret_cast<char *>(&m), sizeof(Maquina))){
        maquinas.push_back(m);
    }
    archivo.close();
}

void guardarMaquinas(const vector<Maquina> &maquinas){
    ofstream archivo(ARCHIVO_MAQUINAS, ios::binary | ios::trunc);
    for (int i = 0; i < maquinas.size(); i++){
        archivo.write(reinterpret_cast<const char *>(&maquinas[i]), sizeof(Maquina));
    }
    archivo.close();
}

void cargarProductos(vector<Producto> &productos){
    ifstream archivo(ARCHIVO_PRODUCTOS, ios::binary);
    if (!archivo){
        return; 
    }
    productos.clear(); 
    Producto p;
    while (archivo.read(reinterpret_cast<char *>(&p), sizeof(Producto))){
        productos.push_back(p);
    }
    archivo.close();
}

void guardarProductos(const vector<Producto> &productos){
    ofstream archivo(ARCHIVO_PRODUCTOS, ios::binary | ios::trunc);
    for (size_t i = 0; i < productos.size(); i++){
        archivo.write(reinterpret_cast<const char *>(&productos[i]), sizeof(Producto));
    }
    archivo.close();
}

static void limpiar(){
    cin.clear();
    cin.ignore(10000, '\n');
}

int leerEnteroPositivo(const char *mensaje){
    int valor=0;
    while (true){
        cout << mensaje;
        if (cin>>valor && valor>0){
            limpiar();
            return valor;
        }
        cout<<"Entrada invalida. Ingrese un numero entero mayor a 0"<<endl;
        limpiar();
    }
}

int leerEstadoMaquina(){
    int estado = 0;
    while (true){
        cout << "Ingrese el estado (1: Operativa, 2: Fuera de servicio): ";
        if (!(cin >> estado)){
            cout << "Entrada invalida. Ingrese 1 o 2" << endl;
            limpiar();
            continue;
        }
        limpiar();

        if (estado == 1 || estado == 2)
            return estado;

        cout << "Estado incorrecto. Ingrese 1 o 2" << endl;
    }
}

template <typename T>
int buscarPosicion(const vector<T> &elementos, int cod){
    for (int i = 0; i<elementos.size(); i++){
        if (elementos[i].codigo==cod){
            return static_cast<int>(i);
        }
    }
    return -1;
}

template <typename T>
bool existeCodigo(const vector<T> &elemento, int cod){
    return buscarPosicion(elemento, cod) != -1;
}

template <typename T>
int leerCodigo(const vector<T> &elementos, const char *mensaje){
    while (true){
        int cod = leerEnteroPositivo(mensaje);
        if (!existeCodigo(elementos, cod)){
            return cod;
        }
        cout << "Ese codigo ya existe. Intente con otro" << endl;
    }
}

void ingresarMaquina(vector<Maquina> &maquinas){
    Maquina m{};
    m.codigo = leerCodigo(maquinas, "Ingrese el codigo de la maquina: ");

    while (true){
        cout << "Ingrese la ubicacion: ";
        cin.getline(m.ubicacion, 50);
        if (cin.fail()){
            limpiar();
        }
        if (strlen(m.ubicacion) > 0)
            break;
        cout << "La ubicacion no puede estar vacia" << endl;
    }

    m.estado = leerEstadoMaquina();

    maquinas.push_back(m);
    cout << "Maquina registrada correctamente" << endl;
}

void mostrarMaquinas(const vector<Maquina> &maquinas){
    if (maquinas.empty()){
        cout << "No hay maquinas registradas"<<endl;
        return;
    }

    for (int i=0; i<maquinas.size(); i++){
        int idxEstado=(maquinas[i].estado==1 || maquinas[i].estado==2)? (maquinas[i].estado - 1): 0;
        cout<<"\nCodigo: " << maquinas[i].codigo<<endl;
        cout<<"Ubicacion: " << maquinas[i].ubicacion<<endl;
        cout<<"Estado: "<<ESTADOS_MAQUINA[idxEstado]<<endl;
    }
}

void buscarMaquina(const vector<Maquina> &maquinas, int codigoMaquina){
    int posic = buscarPosicion(maquinas, codigoMaquina);

    if (posic == -1){
        cout << "Maquina no encontrada" << endl;
        return;
    }

    int idxEstado = (maquinas[posic].estado == 1 || maquinas[posic].estado == 2) ? (maquinas[posic].estado - 1) : 0;
    cout << "-----DATOS DE LA MAQUINA-----" << endl;
    cout << "Codigo: " << maquinas[posic].codigo << endl;
    cout << "Ubicacion: " << maquinas[posic].ubicacion << endl;
    cout << "Estado: " << ESTADOS_MAQUINA[idxEstado] << endl;
}

void actualizarEstadoMaquina(vector<Maquina> &maquinas, int codigoMaquina, int nuevoEstado){
    int posic = buscarPosicion(maquinas, codigoMaquina);

    if (posic == -1){
        cout << "Maquina no encontrada" << endl;
        return;
    }

    if (nuevoEstado != 1 && nuevoEstado != 2){
        cout << "Estado no valido" << endl;
        return;
    }

    maquinas[posic].estado = nuevoEstado;
    cout << "Estado actualizado" << endl;
}

void ingresarProducto(vector<Producto> &productos, const vector<Maquina> &maquinas){
    Producto p{};
    p.codigo=leerCodigo(productos,"Ingrese el codigo del producto: ");

    while (true){
        p.codigoMaquina=leerEnteroPositivo("Ingrese el codigo de la maquina: ");
        if (existeCodigo(maquinas, p.codigoMaquina))
            break;
        cout<<"No existe esa maquina. Ingrese otro codigo."<<endl;
    }

    while (true){
        cout<<"Ingrese el nombre del producto: ";
        cin.getline(p.nombre, 30);
        if (cin.fail()){
            limpiar();
        }
        if (strlen(p.nombre) > 0)
            break;
        cout<<"El nombre no puede estar vacio"<<endl;
    }

    while (true){
        cout<<"Ingrese el precio: ";
        if (cin>>p.precio && p.precio > 0.0f){
            limpiar();
            break;
        }
        cout<<"Precio invalido. Ingrese un numero mayor a 0"<<endl;
        limpiar();
    }

    while (true){
        cout<<"Ingrese el stock: ";
        if (cin>>p.stock && p.stock >= 0)
        {
            limpiar();
            break;
        }
        cout<<"Stock invalido. Ingrese un numero entero igual o mayor a 0"<<endl;
        limpiar();
    }

    productos.push_back(p);
    cout<<"Producto registrado"<< endl;
}

void mostrarProductos(const vector<Producto> &productos){
    if (productos.empty()){
        cout<<"No hay productos registrados"<<endl;
        return;
    }

    cout<<"==================== LISTA DE PRODUCTOS ===================="<< endl;
    cout<<left<<setw(8)<<"Codigo"<<setw(10)<<"Maquina"<<setw(22)<<"Nombre"<< right<<setw(12)<<"Precio(Bs)"<<setw(8) <<"Stock"<<endl;
    cout<<string(60,'-')<<endl;

    for (int i = 0; i<productos.size(); i++){
        cout<<left<<setw(8)<<productos[i].codigo<<setw(10)<<productos[i].codigoMaquina<<setw(22) << productos[i].nombre<<right 
            <<setw(12)<<fixed<<setprecision(2)<<productos[i].precio<<setw(8)<<productos[i].stock<<endl;
    }
    cout<<defaultfloat;
}

void reponerStock(vector<Producto> &productos, int codigoProducto, int cantidad){
    int posic = buscarPosicion(productos, codigoProducto);

    if (posic == -1){
        cout << "Producto no encontrado" << endl;
        return;
    }
    if (cantidad <= 0){
        cout << "La cantidad a reponer debe ser mayor a 0" << endl;
        return;
    }
    productos[posic].stock += cantidad;
    cout << "Stock actualizado: " << productos[posic].stock << endl;
}

void consultarReposicionStock(vector<Producto> &productos){
    mostrarProductos(productos);

    char resp = 'n';
    cout << "\nDesea reponer stock de algun producto? (si/no): ";
    if (!(cin >> resp)){
        cout << "Entrada invalida." << endl;
        limpiar();
        return;
    }
    limpiar();

    if (resp == 'si' || resp == 'Si' || resp == 'SI'){
        int codProd = leerEnteroPositivo("Ingrese el codigo del producto: ");
        int cantidad = leerEnteroPositivo("Ingrese la cantidad a reponer: ");
        reponerStock(productos, codProd, cantidad);
        guardarProductos(productos);
    }
    else if (resp == 'no' || resp == 'No' || resp == 'NO'){
        cout << "No se realizo reposicion de stock." << endl;
    }
    else{
        cout << "Respuesta no valida. Ingrese 's' o 'n'." << endl;
    }
}

float calcularValorStockMaquina(const vector<Producto> &productos, int codMaquina){
    float total = 0.0f;

    for (int i=0; i<productos.size(); i++){
        if (productos[i].codigoMaquina==codMaquina){
            total += productos[i].precio * static_cast<float>(productos[i].stock);
        }
    }
    return total;
}

void mostrarValorStockMaquina(const vector<Maquina> &maquinas,const vector<Producto> &productos,int codMaquina){
    if (!existeCodigo(maquinas, codMaquina)){
        cout<<"Maquina no encontrada."<<endl;
        return;
    }

    float valor = calcularValorStockMaquina(productos, codMaquina);

    cout<<"Valor total del stock de la maquina "<<codMaquina<<": Bs. "<<fixed<<setprecision(2)<<valor<<endl;
    cout<<defaultfloat;
}

void eliminarProducto(vector<Producto> &productos, int codigoProducto){
    int posic = buscarPosicion(productos, codigoProducto);

    if (posic == -1){
        cout << "Producto no encontrado" << endl;
        return;
    }
    productos.erase(productos.begin() + posic);
    cout << "Producto eliminado" << endl;
}