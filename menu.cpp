#include <iostream>
#include <cstdlib>
#include <conio.h>

#include "menu.h"
#include "consolaf.h"

void menu() {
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

void instrucciones() {
    system("cls");

    std::cout << "Instrucciones";
    std::cout << "\n presiona las teclas de cursor para avanzar por el mapa";

    getche();
}
