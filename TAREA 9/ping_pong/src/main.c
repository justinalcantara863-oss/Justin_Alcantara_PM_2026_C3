#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#include "../../deps/ncurses/ncurses_min.h"
#include "pong.h"

#include <stdio.h>

#define PUNTOS_PARA_GANAR 7

static void dibujar(WINDOW *pantalla, const PongGame *juego) {
    int ancho = juego->width;
    int alto = juego->height;

    werase(pantalla);
    for (int x = 0; x < ancho; ++x) {
        mvwaddch(pantalla, 0, x, '-');
        mvwaddch(pantalla, alto - 1, x, '-');
    }
    for (int y = 1; y < alto - 1; ++y) {
        mvwaddch(pantalla, y, 0, '|');
        mvwaddch(pantalla, y, ancho - 1, '|');
        mvwaddch(pantalla, y, ancho / 2, ':');
    }
    for (int i = 0; i < juego->paddle_height; ++i) {
        mvwaddch(pantalla, juego->paddle_left_y + i, 2, '|');
        mvwaddch(pantalla, juego->paddle_right_y + i, ancho - 3, '|');
    }
    mvwaddch(pantalla, juego->ball_y, juego->ball_x, 'O');
    mvwprintw(pantalla, 1, ancho / 2 - 5, "%d   %d",
              juego->score_left, juego->score_right);
    mvwaddstr(pantalla, alto - 1, 2,
              "W/S izq | Flechas der | Q salir");
    wrefresh(pantalla);
}

static void iniciar_interfaz(WINDOW *pantalla) {
    cbreak();
    noecho();
    keypad(pantalla, TRUE);
    curs_set(FALSE);
}

int main(void) {
    WINDOW *pantalla = initscr();
    int ancho;
    int alto;
    int salir = 0;

    if (pantalla == NULL) {
        fputs("No se pudo iniciar ncurses.\n", stderr);
        return 1;
    }
    iniciar_interfaz(pantalla);
    ancho = getmaxx(pantalla);
    alto = getmaxy(pantalla);

    if (ancho < 40 || alto < 14) {
        endwin();
        fprintf(stderr, "Amplia la terminal a por lo menos 40 x 14.\n");
        return 1;
    }

    while (!salir) {
        PongGame juego;
        int tecla;

        if (!pong_init(&juego, ancho, alto, PUNTOS_PARA_GANAR)) break;
        nodelay(pantalla, TRUE);

        while (!pong_is_over(&juego)) {
            tecla = wgetch(pantalla);
            if (tecla == 'q' || tecla == 'Q') {
                salir = 1;
                break;
            } else if (tecla == 'w' || tecla == 'W') {
                pong_move_paddle(&juego, 0, -1);
            } else if (tecla == 's' || tecla == 'S') {
                pong_move_paddle(&juego, 0, 1);
            } else if (tecla == KEY_UP) {
                pong_move_paddle(&juego, 1, -1);
            } else if (tecla == KEY_DOWN) {
                pong_move_paddle(&juego, 1, 1);
            }

            pong_tick(&juego);
            dibujar(pantalla, &juego);
            Sleep(45);
        }

        if (salir) break;

        nodelay(pantalla, FALSE);
        mvwprintw(pantalla, alto / 2, ancho / 2 - 8,
                  "Jugador %d gana!", pong_winner(&juego) + 1);
        mvwaddstr(pantalla, alto / 2 + 1, ancho / 2 - 13,
                  "R: jugar de nuevo | Q: salir");
        wrefresh(pantalla);
        do {
            tecla = wgetch(pantalla);
        } while (tecla != 'r' && tecla != 'R' && tecla != 'q' && tecla != 'Q');
        salir = tecla == 'q' || tecla == 'Q';
    }

    endwin();
    return 0;
}
