#include "../src/chess.h"

#include <assert.h>
#include <string.h>

static ChessMove mover(int ff, int fc, int hf, int hc) {
    ChessMove movimiento = {ff, fc, hf, hc, '\0'};
    return movimiento;
}

static void vaciar(ChessGame *juego) {
    memset(juego->tablero, '.', sizeof juego->tablero);
    juego->enroques = 0;
    juego->paso_fila = -1;
    juego->paso_columna = -1;
    juego->numero_jugada = 1;
}

int main(void) {
    ChessGame juego;
    ChessMove movimiento;

    chess_init(&juego);
    assert(juego.blancas_juegan);
    assert(juego.tablero[7][4] == 'K' && juego.tablero[0][4] == 'k');
    assert(chess_estado(&juego) == CHESS_EN_CURSO);
    assert(chess_mover(&juego, mover(6, 4, 4, 4)));
    assert(juego.tablero[4][4] == 'P' && !juego.blancas_juegan);
    assert(!chess_mover(&juego, mover(6, 3, 4, 3)));
    assert(!juego.blancas_juegan);
    assert(!chess_es_movimiento_legal(&juego, mover(0, 1, 2, 1)));

    chess_init(&juego);
    assert(chess_mover(&juego, mover(6, 5, 5, 5)));
    assert(chess_mover(&juego, mover(1, 4, 3, 4)));
    assert(chess_mover(&juego, mover(6, 6, 4, 6)));
    movimiento = mover(0, 3, 4, 7);
    assert(chess_es_movimiento_legal(&juego, movimiento));
    assert(chess_mover(&juego, movimiento));
    assert(chess_estado(&juego) == CHESS_JAQUE_MATE);

    chess_init(&juego);
    juego.tablero[7][5] = '.';
    juego.tablero[7][6] = '.';
    assert(chess_mover(&juego, mover(7, 4, 7, 6)));
    assert(juego.tablero[7][6] == 'K' && juego.tablero[7][5] == 'R');
    assert((juego.enroques & (CHESS_ENROQUE_BLANCO_CORTO |
                              CHESS_ENROQUE_BLANCO_LARGO)) == 0);

    chess_init(&juego);
    juego.tablero[7][5] = '.';
    juego.tablero[7][6] = '.';
    juego.tablero[0][5] = 'r';
    for (int fila = 1; fila < 7; ++fila) juego.tablero[fila][5] = '.';
    assert(chess_casilla_atacada(&juego, 7, 5, 0));
    assert(!chess_es_movimiento_legal(&juego, mover(7, 4, 7, 6)));

    chess_init(&juego);
    vaciar(&juego);
    juego.blancas_juegan = 0;
    juego.tablero[7][4] = 'K';
    juego.tablero[0][4] = 'k';
    juego.tablero[3][4] = 'P';
    juego.tablero[1][3] = 'p';
    assert(chess_mover(&juego, mover(1, 3, 3, 3)));
    assert(juego.paso_fila == 2 && juego.paso_columna == 3);
    assert(chess_mover(&juego, mover(3, 4, 2, 3)));
    assert(juego.tablero[2][3] == 'P' && juego.tablero[3][3] == '.');

    chess_init(&juego);
    vaciar(&juego);
    juego.tablero[7][4] = 'K';
    juego.tablero[0][4] = 'k';
    juego.tablero[1][0] = 'P';
    movimiento = mover(1, 0, 0, 0);
    movimiento.promocion = 'N';
    assert(chess_mover(&juego, movimiento));
    assert(juego.tablero[0][0] == 'N');

    chess_init(&juego);
    vaciar(&juego);
    juego.tablero[7][4] = 'K';
    juego.tablero[6][4] = 'R';
    juego.tablero[0][0] = 'k';
    juego.tablero[0][4] = 'r';
    assert(!chess_rey_en_jaque(&juego, 1));
    assert(!chess_es_movimiento_legal(&juego, mover(6, 4, 6, 3)));

    chess_init(&juego);
    vaciar(&juego);
    juego.blancas_juegan = 0;
    juego.tablero[0][0] = 'k';
    juego.tablero[2][2] = 'K';
    juego.tablero[2][1] = 'Q';
    assert(!chess_rey_en_jaque(&juego, 0));
    assert(chess_estado(&juego) == CHESS_AHOGADO);

    return 0;
}
