#include <cstdio>
#include <fstream>
#include <string>

#include "mapa.h"
#include "consolaf.h"

constexpr char MURO = static_cast<char>(178);

void imprimir_mapa(const char mapa[FILAS][ANCHO]) {
    for (int y = 0; y < FILAS; ++y) {
        for (int x = 0; x < ANCHO_VISIBLE; ++x) {
            std::putchar(mapa[y][x]);
        }

        std::putchar('\n');
    }
}

bool cargar_mapa(
    const char* archivo,
    char mapa[FILAS][ANCHO]
) {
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

bool validarXY(
    const char mapa[FILAS][ANCHO],
    int x,
    int y
) {
    if (x < 0 || x >= ANCHO_VISIBLE ||
        y < 0 || y >= FILAS) {
        return false;
    }

    return mapa[y][x] != MURO;
}

void imprimir_items(const char items[FILAS][ANCHO]) {
    for (int y = 0; y < FILAS; ++y) {
        for (int x = 0; x < ANCHO_VISIBLE; ++x) {
            if (items[y][x] == 'O') {
                gotoxy(x, y);
                std::putchar(items[y][x]);
            }
        }
    }
}

bool cargar_items(
    const char* archivo,
    const char mapa[FILAS][ANCHO],
    char items[FILAS][ANCHO]
) {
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
            if (linea[x] == 'O') {
                // No permitir objetos colocados dentro de un muro.
                if (mapa[y][x] == MURO) {
                    return false;
                }

                items[y][x] = 'O';
            }
            else if (linea[x] == '#' || linea[x] == '.') {
                items[y][x] = 'X';
            }
            else {
                return false;
            }
        }

        items[y][ANCHO_VISIBLE] = '\0';
    }

    if (std::getline(entrada, linea)) {
        return false;
    }

    return true;
}
