#ifndef MENU_H
#define MENU_H

void mostrarMenu();       // incluir en .h

#endif

//.cpp 
#include "menu.h"
#include "carrera.h"
#include "estadisticas.h"
#include "utilidades.h"
#include <iostream>
using namespace std;

void mostrarMenu() {
    int opcion = 0;

    do {
        limpiarPantalla();

        cout << "===== MENU PRINCIPAL =====\n";
        cout << "1. Iniciar carrera\n";
        cout << "2. Ver estadísticas\n";
        cout << "3. Salir\n";
        cout << "Seleccione una opción: ";
        cin >> opcion;

        switch (opcion) {
            case 1: correrCarrera(); break;
            case 2: mostrarEstadisticas(); break;
            case 3: cout << "Saliendo...\n"; break;
            default: cout << "Opción inválida.\n"; break;
        }

        pausar();

    } while (opcion != 3);
}