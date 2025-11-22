#include "carrera.h"
#include "utilidades.h"
#include <iostream>
#include <string>
#include <random>
#include <vector>
#include <fstream>
using namespace std;

const int META = 25;

struct Jugador {
    string nombre;
    char simbolo;
    int posicion = 0;
    bool termino = false;
    int ordenLlegada = 0;
};

vector<Jugador> jugadores;

// Avanza un caballo aleatoriamente 0, 1 o 2 posiciones
int avanceAleatorio() {
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> dist(0, 2);
    return dist(gen);
}

// Muestra la pista completa
void mostrarPista() {
    limpiarPantalla();
    cout << "===== CARRERA DE CABALLOS =====\n";
    cout << "(Meta en la columna " << META << ")\n\n";

    for (auto& j : jugadores) {
        cout << j.nombre << " ";
        for (int i = 0; i < j.posicion; i++) cout << " ";
        cout << j.simbolo;

        int restantes = META - j.posicion;
        for (int i = 0; i < restantes; i++) cout << " ";

        cout << "🏁 META\n";
    }
}

// Guarda la carrera en un archivo
void guardarCarrera(int totalLlegados) {
    ofstream file("carreras.txt", ios::app);
    if (!file) return;

    file << "\n=== Nueva carrera ===\n";
    file << "Participantes:\n";

    for (auto &j : jugadores) 
        file << "- " << j.nombre << "\n";

    file << "\nOrden de llegada:\n";
    for (int pos = 1; pos <= totalLlegados; pos++) {
        for (auto &j : jugadores)
            if (j.ordenLlegada == pos)
                file << pos << ". " << j.nombre << "\n";
    }

    file << "\n======================\n";
    file.close();
}

void correrCarrera() {
    int cantidad;
    cout << "Ingrese el número de jugadores (2-5): ";
    cin >> cantidad;

    if (cantidad < 2 || cantidad > 5) {
        cout << "Cantidad inválida.\n";
        return;
    }

    jugadores.clear();

    // Registrar jugadores
    for (int i = 0; i < cantidad; i++) {
        Jugador j;
        cout << "Nombre del jugador " << (i+1) << ": ";
        cin >> j.nombre;
        j.simbolo = 'A' + i;
        jugadores.push_back(j);
    }

    int llegados = 0;
    int orden = 1;

    // Carrera
    while (llegados < cantidad) {

        for (auto &j : jugadores) {

            if (!j.termino) {
                j.posicion += avanceAleatorio();

                if (j.posicion >= META) {
                    j.posicion = META;
                    j.termino = true;
                    j.ordenLlegada = orden++;
                    llegados++;
                }
            }
        }

        mostrarPista();
        this_thread::sleep_for(chrono::milliseconds(300));
    }

    mostrarPista();
    guardarCarrera(llegados);

    cout << "\nGANADOR: " << jugadores[0].nombre << "\n";
    for (auto &j : jugadores)
        if (j.ordenLlegada == 1)
            cout << j.nombre << " ha ganado!\n";
}

//incluir en .h

#ifndef CARRERA_H
#define CARRERA_H

void correrCarrera();

#endif