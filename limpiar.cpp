#include "utilidades.h"
#include <iostream>
#include <cstdlib>
using namespace std;

void limpiarPantalla() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void pausar() {
    cout << "\nPresione ENTER para continuar...";
    cin.ignore();
    cin.get();
}

//incluir en archivos .h esto
#ifndef UTILIDADES_H
#define UTILIDADES_H

void limpiarPantalla();
void pausar();

#endif