#ifndef MAPA_H_INCLUDED
#define MAPA_H_INCLUDED

    #include <stdbool.h>
    #ifdef __cplusplus
    extern "C" {
    #endif
        constexpr int FILAS = 29;
        constexpr int ANCHO = 120;
        void imprimir_mapa(const char mapa[FILAS][ANCHO]);
        bool cargar_mapa( const char* archivo, char mapa[FILAS][ANCHO] );
        bool validarXY( const char mapa[FILAS][ANCHO], int x, int y );
        void instrucciones();
        void menu();
    #ifdef __cplusplus
    }
    #endif

#endif
