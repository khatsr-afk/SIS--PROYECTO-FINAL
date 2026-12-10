#include <iostream>
#include <cstring>
#include <vector>

using namespace std;

struct Maquina {
    int codigo;
    char ubicacion[50];
    int estado; 
};

struct Incidencia {
    int codigoIncidencia;
    int codigoMaquina;
    char descripcion[100];
    int atendida; 
};

vector<Maquina> maquinas;
vector<Incidencia> incidencias;

int buscarPosicionIncidencia(int codigo) {
    for (int i = 0; i < static_cast<int>(incidencias.size()); i++) {
        if (incidencias[i].codigoIncidencia == codigo) {
            return i;
        }
    }
    return -1;
}

bool existeCodigoIncidencia(int codigo) {
    return buscarPosicionIncidencia(codigo) != -1;
}

int contarIncidenciasPendientes(int codigoMaquina) {
    int pendientes = 0;
    for (int i = 0; i < static_cast<int>(incidencias.size()); i++) {
        if (incidencias[i].codigoMaquina == codigoMaquina && incidencias[i].atendida == 0) {
            pendientes++;
        }
    }
    return pendientes;
}

bool requiereMantenimiento(int pendientes) {
    return pendientes > 0;
}

static bool existeMaquinaPorCodigo(int codigoMaquina) {
    for (int i = 0; i < static_cast<int>(maquinas.size()); i++) {
        if (maquinas[i].codigo == codigoMaquina) {
            return true;
        }
    }
    return false;
}

int leerCodigo() {
    int codigo = 0;
    while (true) {
        cout << "Ingrese codigo entero positivo: ";
        if (cin >> codigo && codigo > 0) {
            cin.ignore(1000, '\n');
            return codigo;
        }
        cout << "Entrada invalida. Debe ingresar un numero entero mayor a 0.\n";
        cin.clear();
        cin.ignore(1000, '\n');
    }
}

Incidencia ingresarIncidencia() {
    Incidencia nueva;
    nueva.atendida = 0;

    while (true) {
        cout << "--- Codigo de incidencia ---\n";
        int cod = leerCodigo();
        if (!existeCodigoIncidencia(cod)) {
            nueva.codigoIncidencia = cod;
            break;
        }
        cout << "Ya existe una incidencia con ese codigo. Intente con otro.\n";
    }

    while (true) {
        cout << "--- Codigo de maquina afectada ---\n";
        int codMaq = leerCodigo();
        if (existeMaquinaPorCodigo(codMaq)) {
            nueva.codigoMaquina = codMaq;
            break;
        }
        cout << "La maquina ingresada no existe en el registro. Intente nuevamente.\n";
    }

    while (true) {
        cout << "Ingrese descripcion de la falla: ";
        cin.getline(nueva.descripcion, sizeof(nueva.descripcion));
        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
        }
        if (strlen(nueva.descripcion) > 0) {
            break;
        }
        cout << "La descripcion no puede estar vacia.\n";
    }

    return nueva;
}

void actualizarEstadoMaquina(int codigoMaquina, int nuevoEstado) {
    if (nuevoEstado != 1 && nuevoEstado != 2) {
        return;
    }
    for (int i = 0; i < static_cast<int>(maquinas.size()); i++) {
        if (maquinas[i].codigo == codigoMaquina) {
            maquinas[i].estado = nuevoEstado;
            break;
        }
    }
}

void registrarIncidencia(Incidencia nuevaIncidencia) {
    nuevaIncidencia.atendida = 0;
    incidencias.push_back(nuevaIncidencia);

    actualizarEstadoMaquina(nuevaIncidencia.codigoMaquina, 2);

    cout << "\n[ALERTA] Incidencia #" << nuevaIncidencia.codigoIncidencia
         << " registrada en la maquina #" << nuevaIncidencia.codigoMaquina
         << ". El estado de la maquina cambio automaticamente a FUERA DE SERVICIO (2).\n";
}

void atenderIncidencia(int codigoIncidencia) {
    int pos = buscarPosicionIncidencia(codigoIncidencia);
    if (pos == -1) {
        cout << "No se encontro una incidencia con el codigo " << codigoIncidencia << ".\n";
        return;
    }

    if (incidencias[pos].atendida == 1) {
        cout << "La incidencia #" << codigoIncidencia << " ya se encuentra atendida.\n";
        return;
    }

    incidencias[pos].atendida = 1;
    int codMaq = incidencias[pos].codigoMaquina;
    int pendientes = contarIncidenciasPendientes(codMaq);

    cout << "Incidencia #" << codigoIncidencia << " marcada como ATENDIDA.\n";

    if (requiereMantenimiento(pendientes)) {
        cout << "La maquina #" << codMaq << " aun tiene " << pendientes
             << " incidencia(s) pendiente(s). Permanece en FUERA DE SERVICIO (2).\n";
    } else {
        actualizarEstadoMaquina(codMaq, 1);
        cout << "[AVISO] No quedan fallas pendientes en la maquina #" << codMaq
             << ". Su estado volvio automaticamente a OPERATIVA (1).\n";
    }
}

void mostrarIncidencias() {
    if (incidencias.empty()) {
        cout << "No hay incidencias registradas.\n";
        return;
    }

    cout << "\n--- LISTADO DE INCIDENCIAS ---\n";
    for (int i = 0; i < static_cast<int>(incidencias.size()); i++) {
        string estadoTexto = (incidencias[i].atendida == 1) ? "Atendida" : "Pendiente";
        cout << "Codigo: " << incidencias[i].codigoIncidencia
             << " | Maquina: " << incidencias[i].codigoMaquina
             << " | Estado: " << estadoTexto
             << " | Descripcion: " << incidencias[i].descripcion << "\n";
    }
}

void mostrarReporteIncidenciasPendientes() {
    cout << "\n--- REPORTE DE MAQUINAS CON INCIDENCIAS PENDIENTES ---\n";
    int totalConFallas = 0;

    for (int i = 0; i < static_cast<int>(maquinas.size()); i++) {
        int pendientes = contarIncidenciasPendientes(maquinas[i].codigo);
        if (requiereMantenimiento(pendientes)) {
            cout << "Maquina #" << maquinas[i].codigo
                 << " (" << maquinas[i].ubicacion << ")"
                 << " -> Fallas pendientes: " << pendientes << "\n";
            totalConFallas++;
        }
    }

    if (totalConFallas == 0) {
        cout << "No hay maquinas con incidencias pendientes.\n";
    }
}

void gestionarIncidencia() {
    int opcion = -1;

    while (opcion != 0) {
        cout << "\n--- GESTION DE INCIDENCIAS ---\n";
        cout << "1. Registrar nueva incidencia\n";
        cout << "2. Atender incidencia\n";
        cout << "3. Mostrar todas las incidencias\n";
        cout << "0. Volver al menu principal\n";
        cout << "Seleccione una opcion: ";

        if (!(cin >> opcion)) {
            cout << "Entrada invalida. Ingrese un numero.\n";
            cin.clear();
            cin.ignore(1000, '\n');
            opcion = -1;
            continue;
        }
        cin.ignore(1000, '\n');

        switch (opcion) {
            case 1: {
                Incidencia nueva = ingresarIncidencia();
                registrarIncidencia(nueva);
                break;
            }
            case 2: {
                cout << "--- Codigo de incidencia a atender ---\n";
                int cod = leerCodigo();
                atenderIncidencia(cod);
                break;
            }
            case 3:
                mostrarIncidencias();
                break;
            case 0:
                cout << "Volviendo al menu principal...\n";
                break;
            default:
                cout << "Opcion no valida.\n";
                break;
        }
    }
}