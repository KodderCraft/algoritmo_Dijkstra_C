#include <iostream>
#include <vector>
#include <queue>
#include <limits>
#include <algorithm>

using namespace std;

const int INF = numeric_limits<int>::max();

struct Nodo {
    int id;
    int distancia;
    
    bool operator>(const Nodo& otro) const {
        return distancia > otro.distancia;
    }
};

class Grafo {
private:
    int vertices;
    vector<vector<pair<int, int>>> adyacencia; // {vecino, peso}
    
public:
    Grafo(int v) : vertices(v) {
        adyacencia.resize(v);
    }
    
    void agregarArista(int u, int v, int peso) {
        adyacencia[u].push_back({v, peso});
        adyacencia[v].push_back({u, peso}); // Grafo no dirigido
    }
    
    void dijkstra(int inicio) {
        vector<int> distancia(vertices, INF);
        vector<int> padre(vertices, -1);
        priority_queue<Nodo, vector<Nodo>, greater<Nodo>> pq;
        
        distancia[inicio] = 0;
        pq.push({inicio, 0});
        
        while (!pq.empty()) {
            Nodo actual = pq.top();
            pq.pop();
            
            int u = actual.id;
            
            // Si ya encontramos un camino mejor, ignorar
            if (actual.distancia > distancia[u]) continue;
            
            // Revisar vecinos
            for (auto& arista : adyacencia[u]) {
                int v = arista.first;
                int peso = arista.second;
                
                if (distancia[u] + peso < distancia[v]) {
                    distancia[v] = distancia[u] + peso;
                    padre[v] = u;
                    pq.push({v, distancia[v]});
                }
            }
        }
        
        // Mostrar resultados
        cout << "\n=== ALGORITMO DE DIJKSTRA ===" << endl;
        cout << "Nodo de inicio: " << inicio << endl;
        cout << "\n--- Distancias minimas ---" << endl;
        
        for (int i = 0; i < vertices; i++) {
            cout << "Nodo " << i << ": ";
            if (distancia[i] == INF) {
                cout << "Infinito (no alcanzable)" << endl;
            } else {
                cout << distancia[i] << endl;
            }
        }
        
        cout << "\n--- Rutas ---" << endl;
        for (int i = 0; i < vertices; i++) {
            if (i != inicio && distancia[i] != INF) {
                cout << "Ruta " << inicio << " -> " << i << ": ";
                
                vector<int> ruta;
                int actual = i;
                while (actual != -1) {
                    ruta.push_back(actual);
                    actual = padre[actual];
                }
                
                reverse(ruta.begin(), ruta.end());
                for (int j = 0; j < ruta.size(); j++) {
                    cout << ruta[j];
                    if (j < ruta.size() - 1) cout << " -> ";
                }
                cout << " (distancia: " << distancia[i] << ")" << endl;
            }
        }
    }
};

int main() {
    // Crear grafo con 6 nodos
    Grafo g(6);
    
    // Agregar aristas (nodo1, nodo2, peso)
    g.agregarArista(0, 1, 4);
    g.agregarArista(0, 2, 2);
    g.agregarArista(1, 2, 1);
    g.agregarArista(1, 3, 5);
    g.agregarArista(2, 3, 8);
    g.agregarArista(2, 4, 10);
    g.agregarArista(3, 4, 2);
    g.agregarArista(3, 5, 6);
    g.agregarArista(4, 5, 3);
    
    // Ejecutar Dijkstra desde nodo 0
    g.dijkstra(0);
    
    return 0;
}
