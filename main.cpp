#include <iostream>
#include <cstdio>
#include <cstdlib>
#include <conio.h>
#include <windows.h>
#include <locale.h>

// Códigos de las teclas de dirección.
constexpr int KEY_UP = 72;
constexpr int KEY_DOWN = 80;
constexpr int KEY_LEFT = 75;
constexpr int KEY_RIGHT = 77;

// Dimensiones del mapa.
constexpr int FILAS = 29;
constexpr int ANCHO = 120;
constexpr int ANCHO_VISIBLE = ANCHO - 1;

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

// --------------------------------------------------
// FUNCIONES DE CONSOLA
// --------------------------------------------------

void gotoxy(int x, int y) {
    HANDLE consola = GetStdHandle(STD_OUTPUT_HANDLE);

    COORD cursor;
    cursor.X = static_cast<SHORT>(x);
    cursor.Y = static_cast<SHORT>(y);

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

// --------------------------------------------------
// FUNCIONES DEL MAPA
// --------------------------------------------------

void imprimir_mapa(const char mapa[FILAS][ANCHO]) {
    for (int y = 0; y < FILAS; ++y) {
        for (int x = 0; x < ANCHO_VISIBLE; ++x) {
            std::putchar(mapa[y][x]);
        }

        std::putchar('\n');
    }
}

bool validarXY(
    const char mapa[FILAS][ANCHO],
    int x,
    int y
) {
    // Comprobar que las coordenadas estén dentro del mapa.
    if (x < 0 || x >= ANCHO_VISIBLE ||
        y < 0 || y >= FILAS) {
        return false;
    }

    // Comprobar que la posición no contenga una pared.
    return mapa[y][x] != MURO;
}

// --------------------------------------------------
// INICIO DEL JUEGO
// --------------------------------------------------

void iniciar() {
    ocultar_cursor();
    setlocale(LC_ALL, "C");

    // Estado del jugador.
    int jx = 1;
    int jy = 1;

    Direccion direccion = Direccion::Arriba;

    // Mapa original: se conserva su distribución.
char mapa[FILAS][ANCHO] = {
        "\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2",
        "\xB2                                                        \xB2                                                            \xB2",
        "\xB2                                                        \xB2                                                            \xB2",
        "\xB2                                                        \xB2                                                            \xB2",
        "\xB2                                                        \xB2                                                            \xB2",
        "\xB2                                                        \xB2                                                            \xB2",
        "\xB2                                                                                                                     \xB2",
        "\xB2                                                                                                                     \xB2",
        "\xB2                                                                                                                     \xB2",
        "\xB2                                                                                                                     \xB2",
        "\xB2                                                                                                                     \xB2",
        "\xB2                                                                                                                     \xB2",
        "\xB2                                                                                                                     \xB2",
        "\xB2                                                                                                                     \xB2",
        "\xB2                                                                                                                     \xB2",
        "\xB2                                                                                                                     \xB2",
        "\xB2                                                                                                                     \xB2",
        "\xB2                                                                                                                     \xB2",
        "\xB2                                                                                                                     \xB2",
        "\xB2                                                                                                                     \xB2",
        "\xB2                                                                                                                     \xB2",
        "\xB2                                                                                                                     \xB2",
        "\xB2                                                                                                                     \xB2",
        "\xB2                                                                                                                     \xB2",
        "\xB2                                                                                                                     \xB2",
        "\xB2                                                                                                                     \xB2",
        "\xB2                                                                                                                     \xB2",
        "\xB2                                                                                                                     \xB2",
        "\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2"
    };

    system("cls");

    std::printf("%s", AZUL);
    imprimir_mapa(mapa);

    Beep(523, 200);
    Beep(659, 200);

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

            // Leer el código de la tecla extendida.
            tecla = getch();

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
                jx = nuevoX;
                jy = nuevoY;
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

// --------------------------------------------------
// INSTRUCCIONES
// --------------------------------------------------

void instrucciones() {
    system("cls");

    std::cout << "Instrucciones";
    std::cout << "\n presiona las teclas de cursor para avanzar por el mapa";

    getche();
}

// --------------------------------------------------
// FUNCIÓN PRINCIPAL
// --------------------------------------------------

int main() {
    setlocale(LC_ALL, "Spanish");

    do {
        system("cls");

        gotoxy(10, 10);
        std::cout << "1 Iniciar";

        gotoxy(10, 11);
        std::cout << "2 instrucciones";

        gotoxy(10, 12);
        std::cout << "3 Salir";

        gotoxy(10, 13);
        std::cout << "Selecciona opcion: ";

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






