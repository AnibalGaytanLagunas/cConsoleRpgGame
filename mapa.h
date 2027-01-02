#ifndef MAPA_H_INCLUDED
#define MAPA_H_INCLUDED

constexpr int FILAS = 29;
constexpr int ANCHO = 120;
constexpr int ANCHO_VISIBLE = ANCHO - 1;

void imprimir_mapa(const char mapa[FILAS][ANCHO]);

bool cargar_mapa(
    const char* archivo,
    char mapa[FILAS][ANCHO]
);

bool validarXY(
    const char mapa[FILAS][ANCHO],
    int x,
    int y
);

#endif
