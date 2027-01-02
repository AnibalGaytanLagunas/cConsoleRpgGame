#include <iostream>
#include <fstream>
#include <string>
#include <conio.h>
#include "mapa.h"
#include "consolaf.h"

constexpr int ANCHO_VISIBLE = ANCHO - 1;
constexpr char JUGADOR = static_cast<char>(178);
constexpr char MURO = static_cast<char>(178);

void imprimir_mapa(const char mapa[FILAS][ANCHO]) {
    for (int y = 0; y < FILAS; ++y) {
        for (int x = 0; x < ANCHO_VISIBLE; ++x) {
            std::putchar(mapa[y][x]);
        }
        std::putchar('\n');
    }
}

bool cargar_mapa( const char* archivo, char mapa[FILAS][ANCHO] ){
    std::ifstream entrada(archivo);

    if (!entrada.is_open()) {
        return false;
    }
    std::string linea;

    for (int y = 0; y < FILAS; ++y) {
        if (!std::getline(entrada, linea) ||
            linea.length() != ANCHO_VISIBLE) {
            return false;
        }

        for (int x = 0; x < ANCHO_VISIBLE; ++x) {
            if (linea[x] == '#') {
                mapa[y][x] = MURO;
            }
            else if (linea[x] == '.') {
                mapa[y][x] = ' ';
            }
            else {
                return false;
            }
        }
        mapa[y][ANCHO_VISIBLE] = '\0';
    }

    if (std::getline(entrada, linea)) {
        return false;
    }

    return true;
}

bool validarXY( const char mapa[FILAS][ANCHO], int x, int y ) {
    // Comprobar que las coordenadas estén dentro del mapa.
    if (x < 0 || x >= ANCHO_VISIBLE ||
        y < 0 || y >= FILAS) {
        return false;
    }
    // Comprobar que la posición no contenga una pared.
    return mapa[y][x] != MURO;
}

void instrucciones() {
    system("cls");
    std::cout << "Instrucciones";
    std::cout << "\n presiona las teclas de cursor para avanzar por el mapa";
    getche();
}
void menu(){
    system("cls");
    gotoxy(10, 10);
    std::cout << "1 Iniciar";
    gotoxy(10, 11);
    std::cout << "2 instrucciones";
    gotoxy(10, 12);
    std::cout << "3 Salir";
    gotoxy(10, 13);
    std::cout << "Selecciona opcion: ";
}
