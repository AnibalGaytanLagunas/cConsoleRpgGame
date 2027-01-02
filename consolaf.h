#ifndef CONSOLAF_H_INCLUDED
#define CONSOLAF_H_INCLUDED

    #ifdef __cplusplus
    extern "C" {
    #endif
        void gotoxy(int x, int y);
        void ocultar_cursor();
        void limpiar_pantalla();
    #ifdef __cplusplus
    }
    #endif

#endif
