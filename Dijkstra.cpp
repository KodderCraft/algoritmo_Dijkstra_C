#include <iostream>
#include <vector>
#include <queue>
#include <limits>
#include <algorithm>
#include <cmath>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>

using namespace std;

const int INF = numeric_limits<int>::max();
const int WINDOW_WIDTH = 1200;
const int WINDOW_HEIGHT = 800;

struct Nodo {
    int id;
    int distancia;
    
    bool operator>(const Nodo& otro) const {
        return distancia > otro.distancia;
    }
};

struct Posicion {
    float x, y;
};

class Grafo {
public:
    int vertices;
    vector<vector<pair<int, int>>> adyacencia;
    vector<Posicion> posiciones;
    vector<int> distancias;
    vector<int> padres;
    
    Grafo(int v) : vertices(v) {
        adyacencia.resize(v);
        posiciones.resize(v);
        distancias.assign(v, INF);
        padres.assign(v, -1);
        generarPosiciones();
    }
    
    void generarPosiciones() {
        // Distribuir nodos en círculo
        float radius = 250;
        float centerX = WINDOW_WIDTH / 2.0f;
        float centerY = WINDOW_HEIGHT / 2.0f;
        
        for (int i = 0; i < vertices; i++) {
            float angle = (2 * 3.14159f * i) / vertices;
            posiciones[i].x = centerX + radius * cos(angle);
            posiciones[i].y = centerY + radius * sin(angle);
        }
    }
    
    void agregarArista(int u, int v, int peso) {
        adyacencia[u].push_back({v, peso});
        adyacencia[v].push_back({u, peso});
    }
    
    void dijkstra(int inicio) {
        distancias.assign(vertices, INF);
        padres.assign(vertices, -1);
        priority_queue<Nodo, vector<Nodo>, greater<Nodo>> pq;
        
        distancias[inicio] = 0;
        pq.push({inicio, 0});
        
        while (!pq.empty()) {
            Nodo actual = pq.top();
            pq.pop();
            
            int u = actual.id;
            
            if (actual.distancia > distancias[u]) continue;
            
            for (auto& arista : adyacencia[u]) {
                int v = arista.first;
                int peso = arista.second;
                
                if (distancias[u] + peso < distancias[v]) {
                    distancias[v] = distancias[u] + peso;
                    padres[v] = u;
                    pq.push({v, distancias[v]});
                }
            }
        }
        
        imprimirResultados(inicio);
    }
    
    void imprimirResultados(int inicio) {
        cout << "\n=== ALGORITMO DE DIJKSTRA ===" << endl;
        cout << "Nodo de inicio: " << inicio << endl;
        cout << "\n--- Distancias minimas ---" << endl;
        
        for (int i = 0; i < vertices; i++) {
            cout << "Nodo " << i << ": ";
            if (distancias[i] == INF) {
                cout << "Infinito" << endl;
            } else {
                cout << distancias[i] << endl;
            }
        }
    }
};

void dibujarCirculo(float x, float y, float radio) {
    glBegin(GL_TRIANGLE_FAN);
    for (int i = 0; i <= 30; i++) {
        float angle = (2.0f * 3.14159f * i) / 30;
        glVertex2f(x + radio * cos(angle), y + radio * sin(angle));
    }
    glEnd();
}

void dibujarLinea(float x1, float y1, float x2, float y2, float grosor) {
    glLineWidth(grosor);
    glBegin(GL_LINES);
    glVertex2f(x1, y1);
    glVertex2f(x2, y2);
    glEnd();
    glLineWidth(1.0f);
}

void renderizar(Grafo& grafo) {
    glClear(GL_COLOR_BUFFER_BIT);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0, WINDOW_WIDTH, WINDOW_HEIGHT, 0, -1, 1);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    
    // Dibujar aristas
    glColor3f(0.5f, 0.5f, 0.5f);
    for (int u = 0; u < grafo.vertices; u++) {
        for (auto& arista : grafo.adyacencia[u]) {
            int v = arista.first;
            if (u < v) { // Evitar dibujar dos veces
                float x1 = grafo.posiciones[u].x;
                float y1 = grafo.posiciones[u].y;
                float x2 = grafo.posiciones[v].x;
                float y2 = grafo.posiciones[v].y;
                
                dibujarLinea(x1, y1, x2, y2, 2.0f);
                
                // Dibujar peso en la mitad de la línea
                float midX = (x1 + x2) / 2;
                float midY = (y1 + y2) / 2;
            }
        }
    }
    
    // Dibujar nodos
    for (int i = 0; i < grafo.vertices; i++) {
        if (grafo.distancias[i] == INF) {
            glColor3f(0.8f, 0.8f, 0.8f); // Gris - no alcanzable
        } else {
            glColor3f(0.2f, 0.6f, 0.9f); // Azul - alcanzable
        }
        
        dibujarCirculo(grafo.posiciones[i].x, grafo.posiciones[i].y, 30);
        
        // Nodo inicial en rojo
        if (grafo.distancias[i] == 0) {
            glColor3f(1.0f, 0.2f, 0.2f);
            dibujarCirculo(grafo.posiciones[i].x, grafo.posiciones[i].y, 25);
        }
    }
    
    glFlush();
}

int main() {
    // Inicializar GLFW
    if (!glfwInit()) {
        cerr << "Error: No se pudo inicializar GLFW" << endl;
        return -1;
    }
    
    GLFWwindow* ventana = glfwCreateWindow(WINDOW_WIDTH, WINDOW_HEIGHT, 
                                           "Algoritmo de Dijkstra - Visualización OpenGL", 
                                           nullptr, nullptr);
    
    if (!ventana) {
        cerr << "Error: No se pudo crear la ventana" << endl;
        glfwTerminate();
        return -1;
    }
    
    glfwMakeContextCurrent(ventana);
    
    // Crear grafo
    Grafo g(6);
    g.agregarArista(0, 1, 4);
    g.agregarArista(0, 2, 2);
    g.agregarArista(1, 2, 1);
    g.agregarArista(1, 3, 5);
    g.agregarArista(2, 3, 8);
    g.agregarArista(2, 4, 10);
    g.agregarArista(3, 4, 2);
    g.agregarArista(3, 5, 6);
    g.agregarArista(4, 5, 3);
    
    // Ejecutar Dijkstra
    g.dijkstra(0);
    
    // Configurar OpenGL
    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
    
    // Bucle de renderizado
    cout << "Ventana abierta. Presiona ESC para cerrar." << endl;
    while (!glfwWindowShouldClose(ventana)) {
        renderizar(g);
        glfwSwapBuffers(ventana);
        glfwPollEvents();
        
        if (glfwGetKey(ventana, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
            glfwSetWindowShouldClose(ventana, true);
        }
    }
    
    glfwDestroyWindow(ventana);
    glfwTerminate();
    
    return 0;
}
