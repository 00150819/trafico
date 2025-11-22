#include "estadisticas.h"
#include <iostream>
#include <fstream>
#include <string>
using namespace std;

void mostrarEstadisticas() {
    ifstream file("carreras.txt");

    if (!file) {
        cout << "No hay estadísticas disponibles.\n";
        return;
    }

    cout << "\n===== HISTORIAL DE CARRERAS =====\n\n";

    string linea;
    while (getline(file, linea)) {
        cout << linea << endl;
    }

    file.close();
}
//incluir en .h

#ifndef ESTADISTICAS_H
#define ESTADISTICAS_H

void mostrarEstadisticas();

#endif