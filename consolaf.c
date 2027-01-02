#include <windows.h>
#include "consolaf.h"

void gotoxy(int x, int y) {
    HANDLE consola = GetStdHandle(STD_OUTPUT_HANDLE);
    COORD cursor;
    cursor.X = (SHORT)x;
    cursor.Y = (SHORT)y;
    SetConsoleCursorPosition(consola, cursor);
}

void ocultar_cursor() {
    HANDLE consola = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO info;

    if (GetConsoleCursorInfo(consola, &info)) {
        info.bVisible = FALSE;
        SetConsoleCursorInfo(consola, &info);
    }
}

void limpiar_pantalla(){
    system("cls");
}
