#include <iostream>
#include <fstream>
#include <string>

// Límite práctico para representar el infinito en capacidades
const int INF = 2e9;

// 1. Estructura de la Arista Dirigida y Residual
struct Arista {
    int origen;
    int destino;
    int capacidad;
    int flujo;
    Arista* residual; // Puntero al flujo inverso
    Arista* siguiente; // Puntero para la lista enlazada

    Arista(int u, int v, int cap) {
        origen = u;
        destino = v;
        capacidad = cap;
        flujo = 0;
        residual = nullptr;
        siguiente = nullptr;
    }
};

// 2. Estructura de Nodo para la Cola Manual de la BFS
struct NodoCola {
    int dato;
    NodoCola* siguiente;
    NodoCola(int val) : dato(val), siguiente(nullptr) {}
};

// Clase Cola implementada desde cero
class Cola {
private:
    NodoCola* frente;
    NodoCola* final;
public:
    Cola() : frente(nullptr), final(nullptr) {}

    void push(int val) {
        NodoCola* nuevo = new NodoCola(val);
        if (!final) {
            frente = final = nuevo;
            return;
        }
        final->siguiente = nuevo;
        final = nuevo;
    }

    void pop() {
        if (!frente) return;
        NodoCola* temp = frente;
        frente = frente->siguiente;
        if (!frente) final = nullptr;
        delete temp;
    }

    int front() { return frente ? frente->dato : -1; }
    bool empty() { return frente == nullptr; }

    ~Cola() {
        while (!empty()) pop();
    }
};

// 3. Estructura del Vértice de la Lista de Adyacencia
struct Vertice {
    Arista* cabeza;
    Vertice() : cabeza(nullptr) {}
};

// 4. Clase Principal del Grafo de Flujo
class GrafoFlujo {
private:
    int numVertices;
    Vertice* adj;

public:
    GrafoFlujo(int V) {
        numVertices = V;
        adj = new Vertice[V];
    }

    void agregarArista(int u, int v, int capacidad) {
        Arista* ida = new Arista(u, v, capacidad);
        Arista* vuelta = new Arista(v, u, 0); // Capacidad residual inicial es 0

        ida->residual = vuelta;
        vuelta->residual = ida;

        // Insertar al inicio de la lista del vértice u
        ida->siguiente = adj[u].cabeza;
        adj[u].cabeza = ida;

        // Insertar al inicio de la lista del vértice v
        vuelta->siguiente = adj[v].cabeza;
        adj[v].cabeza = vuelta;
    }

    // Algoritmo 1: Búsqueda en Anchura en la Red Residual
    bool BFS(int s, int t, Arista** padre) {
        bool* vish = new bool[numVertices];
        for (int i = 0; i < numVertices; i++) {
            vish[i] = false;
            padre[i] = nullptr;
        }

        Cola q;
        q.push(s);
        vish[s] = true;

        while (!q.empty()) {
            int u = q.front();
            q.pop();

            Arista* actual = adj[u].cabeza;
            while (actual != nullptr) {
                int v = actual->destino;
                // Si no está visitado y queda capacidad disponible en la red residual
                if (!vish[v] && (actual->capacidad - actual->flujo > 0)) {
                    q.push(v);
                    padre[v] = actual;
                    vish[v] = true;
                    if (v == t) {
                        delete[] vish;
                        return true;
                    }
                }
                actual = actual->siguiente;
            }
        }

        delete[] vish;
        return false;
    }

    // Algoritmo de Edmonds-Karp para Flujo Máximo
    int calcularFlujoMaximo(int s, int t) {
        int flujoMaximo = 0;
        Arista** padre = new Arista*[numVertices];

        // Mientras exista un camino de aumento óptimo descubierto por la BFS
        while (BFS(s, t, padre)) {
            int flujoCamino = INF;

            // Paso 1: Encontrar el cuello de botella en el camino hallado
            for (int v = t; v != s; v = padre[v]->origen) {
                Arista* edge = padre[v];
                int capacidadResidual = edge->capacidad - edge->flujo;
                if (capacidadResidual < flujoCamino) {
                    flujoCamino = capacidadResidual;
                }
            }

            // Paso 2: Actualizar las capacidades de la red residual
            for (int v = t; v != s; v = padre[v]->origen) {
                padre[v]->flujo += flujoCamino;
                padre[v]->residual->flujo -= flujoCamino;
            }

            flujoMaximo += flujoCamino;
        }

        delete[] padre;
        return flujoMaximo;
    }

    // Función para identificar e imprimir los Cuellos de Botella (Corte Mínimo)
    void mostrarCuellosDeBotella(int s) {
        bool* vish = new bool[numVertices];
        for (int i = 0; i < numVertices; i++) vish[i] = false;

        Cola q;
        q.push(s);
        vish[s] = true;

        // BFS final para marcar todos los nodos alcanzables en la red residual final
        while (!q.empty()) {
            int u = q.front();
            q.pop();

            Arista* actual = adj[u].cabeza;
            while (actual != nullptr) {
                int v = actual->destino;
                if (!vish[v] && (actual->capacidad - actual->flujo > 0)) {
                    vish[v] = true;
                    q.push(v);
                }
                actual = actual->siguiente;
            }
        }

        // Una arista es cuello de botella si su origen es alcanzable pero su destino no,
        // lo que significa que su capacidad se saturó por completo (flujo == capacidad)
        std::cout << "\n--- CUELLOS DE BOTELLA IDENTIFICADOS (Tuberias Saturadas) ---\n";
        for (int i = 0; i < numVertices; i++) {
            if (vish[i]) {
                Arista* actual = adj[i].cabeza;
                while (actual != nullptr) {
                    if (!vish[actual->destino] && actual->capacidad > 0) {
                        std::cout << "Tuberia saturada: Estacion " << actual->origen 
                                  << " -> Estacion " << actual->destino 
                                  << " [Capacidad Maxima: " << actual->capacidad << " L/s]\n";
                    }
                    actual = actual->siguiente;
                }
            }
        }
        delete[] vish;
    }

    ~GrafoFlujo() {
        for (int i = 0; i < numVertices; i++) {
            Arista* actual = adj[i].cabeza;
            while (actual != nullptr) {
                Arista* temp = actual;
                actual = actual->siguiente;
                delete temp;
            }
        }
        delete[] adj;
    }
};

// 5. Función de Lectura de Archivos (Automatización)
int main() {
    std::string nombreArchivo = "red_agua.txt";
    std::ifstream archivo(nombreArchivo);

    if (!archivo.is_open()) {
        std::cerr << "Error: No se pudo abrir el archivo " << nombreArchivo << "\n";
        return 1;
    }

    int vertices, aristas;
    archivo >> vertices >> aristas;

    GrafoFlujo redHidraulica(vertices);

    int u, v, cap;
    for (int i = 0; i < aristas; i++) {
        archivo >> u >> v >> cap;
        redHidraulica.agregarArista(u, v, cap);
    }
    archivo.close();

    int fuente = 0;          // Planta Central
    int sumidero = vertices - 1; // Hogares Terminales

    std::cout << "Analizando Red Hidraulica Urbana...\n";
    int caudalMaximo = redHidraulica.calcularFlujoMaximo(fuente, sumidero);
    
    std::cout << "Caudal Maximo Total transportado de forma segura: " << caudalMaximo << " L/s\n";

    // Encontrar dónde fallaría el sistema ante sobrepresión
    redHidraulica.mostrarCuellosDeBotella(fuente);

    return 0;
}