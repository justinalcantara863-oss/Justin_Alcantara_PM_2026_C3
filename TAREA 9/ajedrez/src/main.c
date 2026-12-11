#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#include "../../deps/ncurses/ncurses_min.h"
#include "chess.h"

#include <ctype.h>
#include <stdio.h>
#include <string.h>

static void dibujar(WINDOW *pantalla, const ChessGame *juego, int cursor_fila,
                    int cursor_columna, int seleccion_activa,
                    int origen_fila, int origen_columna, const char *mensaje) {
    werase(pantalla);
    mvwaddstr(pantalla, 0, 1,
              "AJEDREZ - Flechas mover | Enter elegir | Q salir");
    for (int fila = 0; fila < 8; ++fila) {
        int y = fila + 2;
        mvwprintw(pantalla, y, 1, "%d", 8 - fila);
        for (int columna = 0; columna < 8; ++columna) {
            char pieza = juego->tablero[fila][columna];
            char simbolo = pieza == '.' ? '.' : pieza;
            int x = 4 + columna * 4;
            int seleccionada = seleccion_activa && fila == origen_fila &&
                               columna == origen_columna;
            int bajo_cursor = fila == cursor_fila && columna == cursor_columna;
            if (seleccionada) {
                mvwprintw(pantalla, y, x, "[%c]", simbolo);
            } else if (bajo_cursor) {
                mvwprintw(pantalla, y, x, ">%c<", simbolo);
            } else {
                mvwprintw(pantalla, y, x, " %c ", simbolo);
            }
        }
    }
    mvwaddstr(pantalla, 10, 4, "  a   b   c   d   e   f   g   h");
    mvwprintw(pantalla, 11, 1, "Turno: %s",
              juego->blancas_juegan ? "blancas" : "negras");
    if (chess_rey_en_jaque(juego, juego->blancas_juegan)) {
        mvwaddstr(pantalla, 11, 20, "JAQUE");
    }
    mvwaddstr(pantalla, 13, 1, mensaje);
    wrefresh(pantalla);
}

static char pedir_promocion(WINDOW *pantalla) {
    int tecla;
    mvwaddstr(pantalla, 13, 1, "Promover a reina, torre, alfil o caballo (Q/R/B/N): ");
    wrefresh(pantalla);
    nodelay(pantalla, FALSE);
    do {
        tecla = wgetch(pantalla);
        if (tecla >= 'a' && tecla <= 'z') tecla -= 'a' - 'A';
    } while (tecla != 'Q' && tecla != 'R' && tecla != 'B' && tecla != 'N');
    nodelay(pantalla, TRUE);
    return (char)tecla;
}

static void iniciar_interfaz(WINDOW *pantalla) {
    cbreak();
    noecho();
    keypad(pantalla, TRUE);
    curs_set(FALSE);
}

int main(void) {
    WINDOW *pantalla = initscr();
    int salir = 0;

    if (pantalla == NULL) {
        fputs("No se pudo iniciar ncurses.\n", stderr);
        return 1;
    }
    iniciar_interfaz(pantalla);
    if (getmaxx(pantalla) < 58 || getmaxy(pantalla) < 16) {
        endwin();
        fputs("Amplia la terminal a por lo menos 58 x 16.\n", stderr);
        return 1;
    }

    while (!salir) {
        ChessGame juego;
        int cursor_fila = 7;
        int cursor_columna = 4;
        int seleccion_activa = 0;
        int origen_fila = -1;
        int origen_columna = -1;
        char mensaje[100] = "Blancas comienzan. Selecciona una pieza con Enter.";
        ChessStatus estado = CHESS_EN_CURSO;
        int tecla;

        chess_init(&juego);
        nodelay(pantalla, TRUE);
        while (estado != CHESS_JAQUE_MATE && estado != CHESS_AHOGADO) {
            dibujar(pantalla, &juego, cursor_fila, cursor_columna,
                    seleccion_activa, origen_fila, origen_columna, mensaje);
            Sleep(60);
            tecla = wgetch(pantalla);
            if (tecla == ERR) continue;
            if (tecla == 'q' || tecla == 'Q') {
                salir = 1;
                break;
            }
            if (tecla == KEY_UP && cursor_fila > 0) --cursor_fila;
            if (tecla == KEY_DOWN && cursor_fila < 7) ++cursor_fila;
            if (tecla == KEY_LEFT && cursor_columna > 0) --cursor_columna;
            if (tecla == KEY_RIGHT && cursor_columna < 7) ++cursor_columna;

            if (tecla == '\n' || tecla == '\r' || tecla == KEY_ENTER || tecla == ' ') {
                if (!seleccion_activa) {
                    if (chess_es_pieza_color(juego.tablero[cursor_fila][cursor_columna],
                                             juego.blancas_juegan)) {
                        seleccion_activa = 1;
                        origen_fila = cursor_fila;
                        origen_columna = cursor_columna;
                        strcpy(mensaje, "Elige el destino con las flechas y Enter.");
                    } else {
                        strcpy(mensaje, "Esa casilla no tiene una pieza propia.");
                    }
                } else {
                    ChessMove movimiento = {origen_fila, origen_columna,
                                            cursor_fila, cursor_columna, '\0'};
                    char pieza = juego.tablero[origen_fila][origen_columna];
                    int ultima = juego.blancas_juegan ? 0 : 7;
                    if ((char)tolower((unsigned char)pieza) == 'p' &&
                        cursor_fila == ultima) {
                        movimiento.promocion = pedir_promocion(pantalla);
                    }
                    if (chess_mover(&juego, movimiento)) {
                        seleccion_activa = 0;
                        estado = chess_estado(&juego);
                        if (estado == CHESS_JAQUE) {
                            strcpy(mensaje, "Jaque.");
                        } else {
                            strcpy(mensaje, "Movimiento realizado.");
                        }
                    } else if (chess_es_pieza_color(
                                   juego.tablero[cursor_fila][cursor_columna],
                                   juego.blancas_juegan)) {
                        origen_fila = cursor_fila;
                        origen_columna = cursor_columna;
                        strcpy(mensaje, "Pieza seleccionada; elige un destino legal.");
                    } else {
                        strcpy(mensaje, "Movimiento ilegal; intenta otro destino.");
                    }
                }
            }
        }

        if (salir) break;
        dibujar(pantalla, &juego, cursor_fila, cursor_columna,
                seleccion_activa, origen_fila, origen_columna, mensaje);
        nodelay(pantalla, FALSE);
        if (estado == CHESS_JAQUE_MATE) {
            mvwprintw(pantalla, 13, 1, "Jaque mate. Ganan las %s.",
                      juego.blancas_juegan ? "negras" : "blancas");
        } else {
            mvwaddstr(pantalla, 13, 1, "Tablas por ahogado.");
        }
        mvwaddstr(pantalla, 14, 1, "R: nueva partida | Q: salir");
        wrefresh(pantalla);
        do {
            tecla = wgetch(pantalla);
        } while (tecla != 'r' && tecla != 'R' && tecla != 'q' && tecla != 'Q');
        salir = tecla == 'q' || tecla == 'Q';
    }

    endwin();
    return 0;
}
