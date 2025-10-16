/******************************************************************************

                              Online C++ Compiler.
               Code, Compile, Run and Debug C++ program online.
Write your code in this editor and press "Run" button to compile and execute it.

*******************************************************************************/

#include <iostream>
#include <pthread.h>
#include <vector>
#include <string>
#include <cmath>
#include <chrono>
using namespace std;

const string OBJETIVO = "ABCDEFGHIJKLMNO#";

// ---------------------------------------------------------
// Estructura para pasar datos a cada hilo
struct DatosPuzzle
{
    string tablero;
    int id;
};

// ---------------------------------------------------------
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

// ---------------------------------------------------------
// Función que ejecutará cada hilo
void *resolverPuzzle(void *arg)
{
    DatosPuzzle *data = (DatosPuzzle *)arg;

    cout << "\n Hilo " << data->id << " evaluando puzzle: " << data->tablero << endl;

    auto start = chrono::high_resolution_clock::now();

    int h1 = heuristica1(data->tablero);
    int h2 = heuristica2(data->tablero);

    auto end = chrono::high_resolution_clock::now();
    double tiempo = chrono::duration<double, milli>(end - start).count();

    cout << "   Heurística 1 (piezas fuera de lugar): " << h1 << endl;
    cout << "   Heurística 2 (distancia Manhattan): " << h2 << endl;
    cout << "   Tiempo de ejecución: " << tiempo << " ms" << endl;

    pthread_exit(nullptr);
}

// ---------------------------------------------------------
// MAIN
int main()
{
    vector<string> puzzles = {
        "ABCDEFGHIJKLMNO#",
        "ABCDEFGHIJKLMN#O",
        "ABCD#FGHEIJKLMNO",
        "A#CDEFGHIJKLMNOB"};

    int n = puzzles.size();
    vector<pthread_t> hilos(n);
    vector<DatosPuzzle> datos(n);

    cout << "\n=== Ejecución paralela con pthreads ===\n";

    auto inicio = chrono::high_resolution_clock::now();

    // Crear un hilo por puzzle
    for (int i = 0; i < n; ++i)
    {
        datos[i] = {puzzles[i], i + 1};
        pthread_create(&hilos[i], nullptr, resolverPuzzle, (void *)&datos[i]);
    }

    // Esperar a que terminen todos
    for (int i = 0; i < n; ++i)
    {
        pthread_join(hilos[i], nullptr);
    }

    auto fin = chrono::high_resolution_clock::now();
    double total = chrono::duration<double, milli>(fin - inicio).count();

    cout << "\n Tiempo total del programa (paralelo): " << total << " ms\n";
    cout << "Hilos ejecutados: " << n << endl;

    return 0;
}
