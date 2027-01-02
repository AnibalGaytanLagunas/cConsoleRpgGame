#include <iostream>
#include <fstream>
#include <string>
#include <cstdio>
#include <cstdlib>
#include <conio.h>
#include <windows.h>
#include <locale.h>
#include "consolaf.h"
#include "mapa.h"
#include "menu.h"

// Códigos de las teclas de dirección.
constexpr int KEY_UP = 72;
constexpr int KEY_DOWN = 80;
constexpr int KEY_LEFT = 75;
constexpr int KEY_RIGHT = 77;

// Configuración del jugador y del mapa.
constexpr int PASOS = 1;
constexpr char JUGADOR = static_cast<char>(178);
constexpr char MURO = static_cast<char>(178);

// Colores ANSI.
constexpr char VERDE[] = "\x1b[32m";
constexpr char AZUL[] = "\x1b[34m";

// Direcciones posibles del jugador.
enum class Direccion {
    Arriba,
    Derecha,
    Abajo,
    Izquierda
};

void iniciar() {
    ocultar_cursor();
    setlocale(LC_ALL, "C");

    // Estado del jugador.
    int jx = 1;
    int jy = 1;
    int piso_x = jx;
    int piso_y = jy;
    int restaura_piso;
    Direccion direccion = Direccion::Arriba;

    char mapa[FILAS][ANCHO]; // Matriz donde se cargará el mapa.
    char items[FILAS][ANCHO]; // Matriz donde se cargarán los items.


    if (!cargar_mapa("mapa.txt", mapa)) {
        limpiar_pantalla();
        std::cout << "Error al cargar el mapa.";
        std::cout << "\nVerifica que mapa.txt tenga 29 filas de 119 caracteres.";
        getch();
        return;
    }


    if (!cargar_items("items.txt", items)) {
        limpiar_pantalla();
        std::cout << "Error al cargar los items.";
        std::cout << "\nVerifica que items.txt tenga 29 filas de 119 caracteres.";
        getch();
        return;
    }
    limpiar_pantalla();
    std::printf("%s", AZUL);
    imprimir_mapa(mapa);
    gotoxy(0, 0);
    imprimir_items(items);
    std::putchar('\n');
    Beep(523, 200);
    Beep(659, 200);
    restaura_piso = mapa[piso_y][piso_x];
    std::printf("%s", VERDE);
    gotoxy(jx, jy);
    std::cout << JUGADOR << '\n';

    while (true) {

        if (kbhit()) {

            int tecla = getch();

            // Ignorar cualquier tecla que no sea una tecla extendida.
            if (tecla != 0 && tecla != 224 && tecla != -32) {
                continue;
            }

            tecla = getch(); // Leer el código de la tecla extendida.

            // Identificar exclusivamente las cuatro flechas.
            switch (tecla) {

                case KEY_UP:
                    direccion = Direccion::Arriba;
                    break;

                case KEY_RIGHT:
                    direccion = Direccion::Derecha;
                    break;

                case KEY_DOWN:
                    direccion = Direccion::Abajo;
                    break;

                case KEY_LEFT:
                    direccion = Direccion::Izquierda;
                    break;

                default:
                    continue;
            }
            // Calcular la posición siguiente.
            int nuevoX = jx;
            int nuevoY = jy;

            switch (direccion) {

                case Direccion::Arriba:
                    nuevoY -= PASOS;
                    break;

                case Direccion::Derecha:
                    nuevoX += PASOS;
                    break;

                case Direccion::Abajo:
                    nuevoY += PASOS;
                    break;

                case Direccion::Izquierda:
                    nuevoX -= PASOS;
                    break;
            }

            // Actualizar solamente si la posición es válida.
            if (validarXY(mapa, nuevoX, nuevoY)) {
                gotoxy(jx, jy); std::putchar(restaura_piso); //std::putchar('\n');
                jx = nuevoX;
                jy = nuevoY;
                restaura_piso = mapa[nuevoY][nuevoX];
            }

            // Dibujar al jugador.
            std::printf("%s", VERDE);
            gotoxy(jx, jy);
            std::cout << JUGADOR << '\n';

            // Mostrar coordenadas.
            gotoxy(0, 29);
            std::printf("%d, %d ", jx, jy);

            Beep(659, 20);
        }
    }
}

int main() {
    setlocale(LC_ALL, "Spanish");
    do {
        menu();
        char opcion = getche();

        if (opcion == '1') {
            iniciar();
        }
        else if (opcion == '2') {
            instrucciones();
        }
        else if (opcion == '3') {
            std::exit(0);
        }
    } while (true);
    return 0;
}
