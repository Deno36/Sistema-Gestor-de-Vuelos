#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <algorithm>

using namespace std;

class Grafo {
private:
    vector<string> nodos;
    vector<vector<int>> matrizAdyacencia;

    // Función auxiliar para buscar el índice de un nodo
    int buscarIndice(const string& id) {
        for (size_t i = 0; i < nodos.size(); i++) {
            if (nodos[i] == id) return i;
        }
        return -1;
    }

public:
    // ================= CRUD NODOS =================

    void agregarNodo(const string& id, bool silencioso = false) {
        if (buscarIndice(id) != -1) {
            if (!silencioso) cout << "El nodo '" << id << "' ya existe.\n";
            return;
        }

        nodos.push_back(id);
        
        // Agregar una nueva columna a las filas existentes
        for (size_t i = 0; i < matrizAdyacencia.size(); i++) {
            matrizAdyacencia[i].push_back(0);
        }
        
        // Agregar una nueva fila llena de ceros
        matrizAdyacencia.push_back(vector<int>(nodos.size(), 0));
        
        if (!silencioso) cout << "Nodo '" << id << "' agregado con exito.\n";
    }

    void editarNodo(const string& idViejo, const string& idNuevo) {
        int idx = buscarIndice(idViejo);
        if (idx == -1) {
            cout << "El nodo '" << idViejo << "' no existe.\n";
            return;
        }
        if (buscarIndice(idNuevo) != -1) {
            cout << "El nombre nuevo '" << idNuevo << "' ya esta en uso.\n";
            return;
        }
        nodos[idx] = idNuevo;
        cout << "Nodo renombrado a '" << idNuevo << "'.\n";
    }

    void eliminarNodo(const string& id) {
        int idx = buscarIndice(id);
        if (idx == -1) {
            cout << "El nodo '" << id << "' no existe.\n";
            return;
        }

        // Eliminar la fila
        matrizAdyacencia.erase(matrizAdyacencia.begin() + idx);
        
        // Eliminar la columna de todas las filas restantes
        for (size_t i = 0; i < matrizAdyacencia.size(); i++) {
            matrizAdyacencia[i].erase(matrizAdyacencia[i].begin() + idx);
        }
        
        // Eliminar el nodo de la lista
        nodos.erase(nodos.begin() + idx);
        cout << "Nodo '" << id << "' y sus conexiones eliminadas.\n";
    }

    void buscarNodo(const string& id) {
        int idx = buscarIndice(id);
        if (idx == -1) {
            cout << "Nodo no encontrado.\n";
            return;
        }
        cout << "Nodo encontrado: [" << id << "] en el indice " << idx << ".\n";
        cout << "Conexiones de salida:\n";
        bool tiene = false;
        for (size_t i = 0; i < matrizAdyacencia[idx].size(); i++) {
            if (matrizAdyacencia[idx][i] > 0) {
                cout << " -> a " << nodos[i] << " (Distancia: " << matrizAdyacencia[idx][i] << ")\n";
                tiene = true;
            }
        }
        if (!tiene) cout << " (Ninguna)\n";
    }

    // ================= CRUD ARISTAS =================

    void agregarArista(const string& origen, const string& destino, int distancia, bool silencioso = false) {
        int idxOri = buscarIndice(origen);
        int idxDes = buscarIndice(destino);

        if (idxOri == -1 || idxDes == -1) {
            if (!silencioso) cout << "Error: Uno o ambos nodos no existen.\n";
            return;
        }
        
        matrizAdyacencia[idxOri][idxDes] = distancia;
        if (!silencioso) cout << "Arista agregada: " << origen << " -> " << destino << " (" << distancia << ")\n";
    }

    void eliminarArista(const string& origen, const string& destino) {
        int idxOri = buscarIndice(origen);
        int idxDes = buscarIndice(destino);

        if (idxOri == -1 || idxDes == -1) {
            cout << "Error: Uno o ambos nodos no existen.\n";
            return;
        }

        if (matrizAdyacencia[idxOri][idxDes] == 0) {
            cout << "No existe una arista entre " << origen << " y " << destino << ".\n";
        } else {
            matrizAdyacencia[idxOri][idxDes] = 0;
            cout << "Arista eliminada.\n";
        }
    }

    void buscarArista(const string& origen, const string& destino) {
        int idxOri = buscarIndice(origen);
        int idxDes = buscarIndice(destino);

        if (idxOri == -1 || idxDes == -1) {
            cout << "Error: Uno o ambos nodos no existen.\n";
            return;
        }

        int dist = matrizAdyacencia[idxOri][idxDes];
        if (dist > 0) {
            cout << "Arista encontrada: " << origen << " -> " << destino << " | Distancia: " << dist << "\n";
        } else {
            cout << "No hay conexion directa entre " << origen << " y " << destino << ".\n";
        }
    }

    // ================= MANEJO DE ARCHIVOS =================

    void cargarDesdeTXT(const string& nombreArchivo) {
        ifstream archivo(nombreArchivo);
        if (!archivo.is_open()) {
            cout << "Error al abrir " << nombreArchivo << " para lectura.\n";
            return;
        }

        string linea;
        bool leyendoNodos = false;
        bool leyendoAristas = false;

        while (getline(archivo, linea)) {
            // Limpiar retornos de carro por si viene de Windows
            if (!linea.empty() && linea.back() == '\r') linea.pop_back();
            if (linea.empty()) continue;

            if (linea == "---Nodos---") {
                leyendoNodos = true;
                leyendoAristas = false;
                continue;
            } else if (linea == "---Aristas---") {
                leyendoNodos = false;
                leyendoAristas = true;
                continue;
            }

            if (leyendoNodos) {
                stringstream ss(linea);
                string id;
                if (getline(ss, id, ',')) {
                    // Limpiar espacios extra
                    id.erase(remove_if(id.begin(), id.end(), ::isspace), id.end());
                    agregarNodo(id, true);
                }
            } else if (leyendoAristas) {
                stringstream ss(linea);
                string origen, destino, distStr;
                if (getline(ss, origen, ',') && getline(ss, destino, ',') && getline(ss, distStr)) {
                    int distancia = stoi(distStr);
                    agregarArista(origen, destino, distancia, true);
                }
            }
        }
        archivo.close();
        cout << "Datos cargados correctamente desde '" << nombreArchivo << "'.\n";
    }

    void guardarEnTXT(const string& nombreArchivo) {
        ofstream archivo(nombreArchivo);
        if (!archivo.is_open()) {
            cout << "Error al guardar " << nombreArchivo << ".\n";
            return;
        }

        archivo << "---Nodos---\n";
        for (const string& nodo : nodos) {
            archivo << nodo << ", 0\n";
        }

        archivo << "---Aristas---\n";
        for (size_t i = 0; i < matrizAdyacencia.size(); i++) {
            for (size_t j = 0; j < matrizAdyacencia[i].size(); j++) {
                if (matrizAdyacencia[i][j] > 0) {
                    archivo << nodos[i] << "," << nodos[j] << "," << matrizAdyacencia[i][j] << "\n";
                }
            }
        }
        archivo.close();
        cout << "Grafo guardado en '" << nombreArchivo << "' exitosamente.\n";
    }

    void guardarMatrizCSV(const string& nombreArchivo) {
        ofstream archivo(nombreArchivo);
        if (!archivo.is_open()) {
            cout << "Error al crear " << nombreArchivo << ".\n";
            return;
        }

        // Encabezados (primera fila vacia en la esquina, luego los nodos destino)
        archivo << "Origen/Destino";
        for (const string& n : nodos) {
            archivo << "," << n;
        }
        archivo << "\n";

        // Filas: Nodo origen y sus distancias
        for (size_t i = 0; i < matrizAdyacencia.size(); i++) {
            archivo << nodos[i];
            for (size_t j = 0; j < matrizAdyacencia[i].size(); j++) {
                archivo << "," << matrizAdyacencia[i][j];
            }
            archivo << "\n";
        }
        archivo.close();
        cout << "Matriz de adyacencia exportada a '" << nombreArchivo << "' exitosamente.\n";
    }
};

void pausar() {
    cout << "\nPresione Enter para continuar...";
    cin.ignore();
    cin.get();
}

int main() {
    Grafo grafo;
    int opcion;
    string str1, str2;
    int distancia;

    // Se carga por defecto si el archivo existe
    grafo.cargarDesdeTXT("Grafo_Vuelos_RyanAir.txt");

    do {
        cout << "\n=========================================\n";
        cout << "       GESTOR DE GRAFOS (VUELOS)         \n";
        cout << "=========================================\n";
        cout << "1. Agregar Nodo\n";
        cout << "2. Editar Nombre de Nodo\n";
        cout << "3. Eliminar Nodo\n";
        cout << "4. Buscar Nodo\n";
        cout << "-----------------------------------------\n";
        cout << "5. Agregar / Editar Arista\n";
        cout << "6. Eliminar Arista\n";
        cout << "7. Buscar Arista\n";
        cout << "-----------------------------------------\n";
        cout << "8. Cargar desde TXT\n";
        cout << "9. Guardar a TXT (Nodos y Aristas)\n";
        cout << "10. Exportar Matriz a CSV\n";
        cout << "0. Salir\n";
        cout << "=========================================\n";
        cout << "Seleccione una opcion: ";
        
        if (!(cin >> opcion)) {
            cin.clear();
            cin.ignore(10000, '\n');
            continue;
        }

        switch (opcion) {
            case 1:
                cout << "Ingrese el codigo/nombre del nuevo nodo: ";
                cin >> str1;
                grafo.agregarNodo(str1);
                break;
            case 2:
                cout << "Nombre actual del nodo: "; cin >> str1;
                cout << "Nuevo nombre: "; cin >> str2;
                grafo.editarNodo(str1, str2);
                break;
            case 3:
                cout << "Nodo a eliminar: "; cin >> str1;
                grafo.eliminarNodo(str1);
                break;
            case 4:
                cout << "Nodo a buscar: "; cin >> str1;
                grafo.buscarNodo(str1);
                break;
            case 5:
                cout << "Nodo origen: "; cin >> str1;
                cout << "Nodo destino: "; cin >> str2;
                cout << "Distancia: "; cin >> distancia;
                grafo.agregarArista(str1, str2, distancia);
                break;
            case 6:
                cout << "Nodo origen: "; cin >> str1;
                cout << "Nodo destino: "; cin >> str2;
                grafo.eliminarArista(str1, str2);
                break;
            case 7:
                cout << "Nodo origen: "; cin >> str1;
                cout << "Nodo destino: "; cin >> str2;
                grafo.buscarArista(str1, str2);
                break;
            case 8:
                cout << "Nombre del archivo TXT a cargar (ej. Grafo_Vuelos_RyanAir.txt): ";
                cin >> str1;
                grafo.cargarDesdeTXT(str1);
                break;
            case 9:
                cout << "Nombre del archivo TXT para guardar: ";
                cin >> str1;
                grafo.guardarEnTXT(str1);
                break;
            case 10:
                cout << "Nombre del archivo CSV para exportar (ej. matriz.csv): ";
                cin >> str1;
                grafo.guardarMatrizCSV(str1);
                break;
            case 0:
                cout << "Saliendo del programa...\n";
                break;
            default:
                cout << "Opcion no valida.\n";
        }
        if (opcion != 0) pausar();

    } while (opcion != 0);

    return 0;
}