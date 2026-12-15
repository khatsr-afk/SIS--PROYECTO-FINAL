#include <iostream>
#include <vector>
#include <cstring>
#include <fstream>
#include "estructuras.h"

using namespace std;

const char ARCHIVO []= "incidencias.dat";

void cargarIncidencias(vector<Incidencia>& incidencias){
    ifstream archivo(ARCHIVO, ios::binary);
    if (!archivo){
        return;
    }
    incidencias.clear();
    Incidencia in;
    while (archivo.read(reinterpret_cast<char*>(&in), sizeof(Incidencia))){
        incidencias.push_back(in);
    }
    archivo.close();
}

void guardarIncidencia(const vector<Incidencia>& incidencias){
	ofstream archivo (ARCHIVO, ios::binary | ios::trunc);
	for (int i=0;i<incidencias.size();i++){
		archivo.write((char*)&incidencias[i], sizeof(Incidencia));
	}
	archivo.close();
}

static void limpiar(){
    cin.clear();
    cin.ignore(10000, '\n');
}

int buscarPosicion(const vector<Incidencia> &incidencias, int codigo){
    for (int i=0; i<incidencias.size(); i++){
        if (incidencias[i].codigoIncidencia == codigo)
            return static_cast<int>(i);
    }
    return -1;
}

bool existeCodigo(const vector<Incidencia> &incidencias, int codigo){
    return buscarPosicion(incidencias, codigo) != -1;
}

int contarPendientes(const vector<Incidencia> &incidencias, int codigoMaquina){
    int pendientes = 0;

    for (int i=0; i<incidencias.size(); i++){
        if (incidencias[i].codigoMaquina == codigoMaquina && incidencias[i].atendida == 0)
            pendientes++;
    }

    return pendientes;
}

bool requiereMantenimiento(int pendientes){
    return pendientes>0;
}

bool existeMaquina(const vector<Maquina> &maquinas, int codigoMaquina){
    for (size_t i=0; i<maquinas.size(); i++){
        if (maquinas[i].codigo == codigoMaquina)
            return true;
    }
    return false;
}

int leerCodigoIncidencia(){
    int codigo=0;

    while (true){
        cout<<"Ingrese el codigo de la incidencia: ";
        if (cin>>codigo && codigo > 0){
            limpiar();
            return codigo;
        }
        cout<<"Entrada invalida. Ingrese un numero entero mayor a 0" << endl;
        limpiar();
    }
}

Incidencia ingresarIncidencia(const vector<Incidencia> &incidencias, const vector<Maquina> &maquinas){
    Incidencia nueva{};
    nueva.atendida = 0;

    while (true){
        int cod = leerCodigoIncidencia();
        if (!existeCodigo(incidencias, cod)){
            nueva.codigoIncidencia = cod;
            break;
        }
        cout<<"Ese codigo de incidencia ya existe. Intente con otro" << endl;
    }

    while (true){
        cout<<"Ingrese el codigo de la maquina afectada: ";
        if (!(cin>>nueva.codigoMaquina)){
            cout<<"Entrada invalida. Ingrese un numero" << endl;
            limpiar();
            continue;
        }
        limpiar();

        if (existeMaquina(maquinas, nueva.codigoMaquina)){
            break;
        }
        cout<<"No existe esa maquina. Ingrese otro codigo" << endl;
    }

    while (true){
        cout<<"Ingrese la descripcion de la falla: ";
        cin.getline(nueva.descripcion, 100);
        if (cin.fail()){
            limpiar();
        }

        if (strlen(nueva.descripcion) > 0)
            break;

        cout<<"La descripcion no puede estar vacia" << endl;
    }

    return nueva;
}

void cambiarEstadoMaquina(vector<Maquina> &maquinas, int codigoMaquina, int nuevoEstado){
    if (nuevoEstado != 1 && nuevoEstado != 2)
        return;

    for (int i=0; i<maquinas.size(); i++){
        if (maquinas[i].codigo == codigoMaquina){
            maquinas[i].estado = nuevoEstado;
            break;
        }
    }
}

void registrarIncidencia(vector<Incidencia> &incidencias, vector<Maquina> &maquinas, Incidencia nuevaIncidencia){
    nuevaIncidencia.atendida = 0;
    incidencias.push_back(nuevaIncidencia);

    cambiarEstadoMaquina(maquinas, nuevaIncidencia.codigoMaquina, 2);

    cout<<"Incidencia #"<<nuevaIncidencia.codigoIncidencia<<" registrada. La maquina #"<<nuevaIncidencia.codigoMaquina
        <<" paso a Fuera de servicio (2)" << endl;
}

void atenderIncidencia(vector<Incidencia> &incidencias, vector<Maquina> &maquinas, int codigoIncidencia)
{
    int pos=buscarPosicion(incidencias, codigoIncidencia);

    if (pos == -1){
        cout<<"Incidencia no encontrada" << endl;
        return;
    }

    if (incidencias[pos].atendida == 1){
        cout << "La incidencia ya esta atendida" << endl;
        return;
    }

    incidencias[pos].atendida = 1;
    int codMaq=incidencias[pos].codigoMaquina;
    int pendientes=contarPendientes(incidencias, codMaq);

    cout<<"Incidencia #" << codigoIncidencia << " marcada como atendida" << endl;

    if (requiereMantenimiento(pendientes)){
        cout<<"La maquina #" << codMaq<<" aun tiene "<< pendientes
            <<" incidencia(s) pendiente(s). Continua en Fuera de servicio (2)" << endl;
    }
    else{
        cambiarEstadoMaquina(maquinas, codMaq, 1);
        cout<<"No quedan incidencias pendientes en la maquina #"<<codMaq
            << ". Volvio a Operativa (1)"<<endl;
    }
}

void mostrarIncidencias(const vector<Incidencia> &incidencias){
    if (incidencias.empty()){
        cout<<"No hay incidencias registradas"<<endl;
        return;
    }

    cout<<"========== LISTA DE INCIDENCIAS =========="<<endl;
    for (int i = 0; i < incidencias.size(); i++){
        const char *estadoTexto = (incidencias[i].atendida == 1) ? "Atendida" : "Pendiente";
        cout<<"Codigo: "<<incidencias[i].codigoIncidencia<<" | Maquina: "<<incidencias[i].codigoMaquina
            <<" | Estado: "<<estadoTexto<<" | Descripcion: "<< incidencias[i].descripcion<<endl;
    }
}

void mostrarIncidenciasPendientes(const vector<Incidencia> &incidencias, const vector<Maquina> &maquinas){
    cout << "========== INCIDENCIAS PENDIENTES ==========" << endl;
    int totalConFallas = 0;

    for (int i = 0; i < maquinas.size(); i++){
        int pendientes = contarPendientes(incidencias, maquinas[i].codigo);
        if (requiereMantenimiento(pendientes)){
            cout<<"Maquina #"<< maquinas[i].codigo<<" ("<<maquinas[i].ubicacion<<")"<<" -> Pendientes: "<< pendientes<< endl;
            totalConFallas++;
        }
    }

    if (totalConFallas==0){
        cout<<"No hay maquinas con incidencias pendientes"<<endl;
    }
}

void gestionarIncidencia(vector<Incidencia> &incidencias, vector<Maquina> &maquinas){
    int opcion = -1;
    while (opcion != 0){
        cout<<"\n--- GESTION DE INCIDENCIAS ---"<<endl;
        cout<<"1. Registrar nueva incidencia"<<endl;
        cout<<"2. Atender incidencia"<<endl;
        cout<<"3. Mostrar todas las incidencias"<<endl;
        cout<<"4. Reporte de incidencias pendientes"<<endl;
        cout<<"0. Volver al menu principal"<<endl;
        cout<<"Seleccione una opcion: ";

        if (!(cin>>opcion)){
            cout<<"Entrada invalida. Ingrese un numero"<<endl;
            limpiar();
            opcion= -1;
            continue;
        }
        limpiar();

        switch (opcion){
            case 1:{
                Incidencia nueva=ingresarIncidencia(incidencias, maquinas);
                registrarIncidencia(incidencias, maquinas, nueva);
                guardarIncidencia(incidencias);
                break;
            }
            case 2:{
                int cod=leerCodigoIncidencia();
                atenderIncidencia(incidencias, maquinas, cod);
                guardarIncidencia(incidencias);
                break;
            }
            case 3:
                mostrarIncidencias(incidencias);
                break;
            case 4:
                mostrarIncidenciasPendientes(incidencias, maquinas);
                break;
            case 0:
                guardarIncidencia(incidencias);
                cout<<"Volviendo al menu principal..." << endl;
                break;
            default:
                cout<<"Opcion no valida" << endl;
                break;
        }
    }
}