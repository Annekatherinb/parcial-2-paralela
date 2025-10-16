#include <iostream>
#include <vector>
#include <string>
#include <queue>
#include <unordered_set>
#include <unordered_map>
#include <algorithm>
#include <cmath>
using namespace std;

const string OBJETIVO = "ABCDEFGHIJKLMNO#";

// Función para imprimir matriz 4x4
void mostrarMatriz(const string &estado)
{
    for (int i = 0; i < 4; ++i)
    {
        for (int j = 0; j < 4; ++j)
            cout << estado[i * 4 + j] << ' ';
        cout << endl;
    }
}

// Ejecuta movimiento si es válido
string mover(const string &estado, const string &accion)
{
    int pos = estado.find('#');
    string nuevo = estado;

    if (accion == "RIGHT" && pos % 4 < 3)
        swap(nuevo[pos], nuevo[pos + 1]);
    else if (accion == "LEFT" && pos % 4 > 0)
        swap(nuevo[pos], nuevo[pos - 1]);
    else if (accion == "UP" && pos / 4 > 0)
        swap(nuevo[pos], nuevo[pos - 4]);
    else if (accion == "DOWN" && pos / 4 < 3)
        swap(nuevo[pos], nuevo[pos + 4]);
    else
    {
        cout << "Acción no válida.\n";
        return estado;
    }

    cout << "Matriz modificada:\n";
    mostrarMatriz(nuevo);
    return nuevo;
}

// Retorna acciones válidas desde el estado actual
vector<string> accionesValidas(const string &estado)
{
    int pos = estado.find('#');
    vector<string> acciones;
    if (pos % 4 < 3)
        acciones.push_back("RIGHT");
    if (pos % 4 > 0)
        acciones.push_back("LEFT");
    if (pos / 4 > 0)
        acciones.push_back("UP");
    if (pos / 4 < 3)
        acciones.push_back("DOWN");
    return acciones;
}

// Genera estados vecinos
vector<pair<string, string>> vecinos(const string &estado)
{
    vector<pair<string, string>> res;
    for (auto &a : accionesValidas(estado))
        res.push_back({mover(estado, a), a});
    return res;
}

// Heurística 1: piezas fuera de lugar
int heuristica1(const string &s)
{
    int c = 0;
    for (int i = 0; i < 16; ++i)
        if (s[i] != '#' && s[i] != OBJETIVO[i])
            ++c;
    return c;
}

// Heurística 2: distancia Manhattan
int heuristica2(const string &s)
{
    int dist = 0;
    for (int i = 0; i < 16; ++i)
    {
        if (s[i] == '#')
            continue;
        int t = s[i] - 'A';
        dist += abs(i / 4 - t / 4) + abs(i % 4 - t % 4);
    }
    return dist;
}

// Algoritmo A* general (parametrizable)
int a_estrella(const string &inicio, int (*heuristica)(const string &))
{
    if (inicio == OBJETIVO)
    {
        cout << "El puzzle ya está resuelto.\n";
        return 0;
    }

    auto cmp = [](auto &a, auto &b)
    { return a.second > b.second; };
    priority_queue<pair<string, int>, vector<pair<string, int>>, decltype(cmp)> open(cmp);
    unordered_map<string, int> g;

    open.push({inicio, heuristica(inicio)});
    g[inicio] = 0;

    while (!open.empty())
    {
        auto nodo = open.top();
        open.pop();
        string actual = nodo.first;
        int f = nodo.second;
        if (actual == OBJETIVO)
        {
            cout << "Número mínimo de movimientos (A*): " << g[actual] << endl;
            return g[actual];
        }
        for (auto &p : vecinos(actual))
        {
            const string &vecino = p.first;
            int nuevo_g = g[actual] + 1;
            if (!g.count(vecino) || nuevo_g < g[vecino])
            {
                g[vecino] = nuevo_g;
                open.push({vecino, nuevo_g + heuristica(vecino)});
            }
        }
    }
    cout << "No hay solución encontrada.\n";
    return -1;
}

int main()
{
    string entrada;
    cout << "Ingrese una cadena de 16 caracteres: ";
    cin >> entrada;

    if (entrada.size() != 16)
    {
        cerr << "Error: la cadena debe tener 16 caracteres.\n";
        return 1;
    }

    cout << "Matriz inicial:\n";
    mostrarMatriz(entrada);

    auto validas = accionesValidas(entrada);
    cout << "Acciones válidas: ";
    for (auto &a : validas)
        cout << a << " ";
    cout << endl;

    string comando;
    cout << "Ingrese una instrucción (RIGHT, LEFT, UP, DOWN): ";
    cin >> comando;
    mover(entrada, comando);

    cout << "\n--- Ejecución A* con heurística 1 ---\n";
    int h1 = a_estrella(entrada, heuristica1);

    cout << "\n--- Ejecución A* con heurística 2 ---\n";
    int h2 = a_estrella(entrada, heuristica2);

    cout << "\nMovimientos requeridos:\n";
    cout << "Heurística 1: " << h1 << "\nHeurística 2: " << h2 << endl;

    return 0;
}
