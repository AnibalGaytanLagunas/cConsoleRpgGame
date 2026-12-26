#include <iostream>
#include <conio.h> //getche
#include <windows.h> //SetConsoleCursorPosition
#include <locale.h> //setlocale
#include <stdio.h> //getch

#define KEY_UP 72
#define KEY_DOWN 80
#define KEY_LEFT 75
#define KEY_RIGHT 77
#define SPACEBAR 32
#define ROJO    "\x1b[31m"
#define VERDE   "\x1b[32m"
#define AMARILLO "\x1b[33m"
#define AZUL    "\x1b[34m"
#define RESET   "\x1b[0m"
#define FILAS 29
#define ANCHO 120

using namespace std;

HANDLE consola = GetStdHandle(STD_OUTPUT_HANDLE);
COORD cursor;
char jugador = static_cast<char>(178);
int pasos = 1;
int jx = 3;
int jy = 3;
int direccion = 0;
char teclaP;
bool esXYvalida = false;



void gotoxy(int x, int y){
    cursor.X = x;
    cursor.Y = y;
    SetConsoleCursorPosition(consola, cursor);
}

void imprimir_mapa(char mapa[FILAS][ANCHO]) {
    for (int y = 0; y < FILAS; y++) {
        for (int x = 0; x < ANCHO; x++) {
            putchar(mapa[y][x]);
        }
        putchar('\n');
    }
}

void ocultar_cursor(void) {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO info;
    GetConsoleCursorInfo(hOut, &info);
    info.bVisible = FALSE;
    SetConsoleCursorInfo(hOut, &info);
}

void mostrar_cursor(void) {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO info;
    GetConsoleCursorInfo(hOut, &info);
    info.bVisible = TRUE;
    SetConsoleCursorInfo(hOut, &info);
}

bool validarXY(char mapa[FILAS][ANCHO],int x,int y){
    bool validado = false;
    if(mapa[y][x] == static_cast<char>(178) )
        validado = false;
    else
        validado = true;
    return validado;
}

void iniciar(){
    ocultar_cursor();
    setlocale(LC_ALL, "C");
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
    printf(AZUL);
    imprimir_mapa(mapa);
    Beep(523, 200); /* Do5 por 200 ms */
    Beep(659, 200); /* Mi5 por 200 ms */
    printf(VERDE);
    gotoxy(jx,jy); cout<<jugador<<"\n";
    while(1){
        if( kbhit() ){
            teclaP = getch();

            if (teclaP == 0 || teclaP == 224 || teclaP == -32) {
                teclaP = getch();
                if (teclaP == KEY_UP) {
                    direccion = 0;
                } else if (teclaP == KEY_RIGHT) {
                    direccion = 1;
                } else if (teclaP == KEY_DOWN) {
                    direccion = 2;
                } else if (teclaP == KEY_LEFT) {
                    direccion = 3;
                } else {
                    continue;
                }
            }
            //Colisión con mapa
            if (direccion == 0){
                esXYvalida = validarXY(mapa,jx,jy-pasos);
                if(esXYvalida)
                    jy = jy - pasos;
            } else if (direccion == 1){
                esXYvalida = validarXY(mapa,jx+pasos,jy);
                if(esXYvalida)
                    jx = jx + pasos;
            } else if (direccion == 2){
                esXYvalida = validarXY(mapa,jx,jy+pasos);
                if(esXYvalida)
                    jy = jy + pasos;
            } else if (direccion == 3){
                esXYvalida = validarXY(mapa,jx-pasos,jy);
                if(esXYvalida)
                    jx = jx - pasos;
            }
            printf(VERDE);
            gotoxy(0,29);printf("%d,%d",jx,jy);
            gotoxy(jx,jy); cout<<jugador<<"\n";
            Beep(659, 20);
        }
    }
}

void instrucciones(){
    system("cls");
    cout<<"Instrucciones";
    cout<<"\n presiona la barra para saltar";
    getche();
}

int main(){
    setlocale(LC_ALL, "Spanish");
    do{
        system("cls");
        gotoxy(10,10); cout<<"1 Iniciar";
        gotoxy(10,11); cout<<"2 instrucciones";
        gotoxy(10,12); cout<<"3 Salir";
        gotoxy(10,13); cout<<"Selecciona opción: ";
        char opcion = getche();
        if(opcion == '1') iniciar();
        else if(opcion == '2') instrucciones();
        else if(opcion == '3') exit(0);
    }while(1);
    return 0;
}
