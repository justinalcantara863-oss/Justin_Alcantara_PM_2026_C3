#ifndef CHESS_H
#define CHESS_H

typedef struct {
    char tablero[8][8];
    int blancas_juegan;
    unsigned int enroques;
    int paso_fila;
    int paso_columna;
    int numero_jugada;
} ChessGame;

typedef struct {
    int desde_fila;
    int desde_columna;
    int hasta_fila;
    int hasta_columna;
    char promocion;
} ChessMove;

typedef enum {
    CHESS_EN_CURSO,
    CHESS_JAQUE,
    CHESS_JAQUE_MATE,
    CHESS_AHOGADO
} ChessStatus;

enum {
    CHESS_ENROQUE_BLANCO_CORTO = 1,
    CHESS_ENROQUE_BLANCO_LARGO = 2,
    CHESS_ENROQUE_NEGRO_CORTO = 4,
    CHESS_ENROQUE_NEGRO_LARGO = 8
};

void chess_init(ChessGame *juego);
int chess_es_movimiento_legal(const ChessGame *juego, ChessMove movimiento);
int chess_mover(ChessGame *juego, ChessMove movimiento);
int chess_casilla_atacada(const ChessGame *juego, int fila, int columna,
                          int atacan_blancas);
int chess_rey_en_jaque(const ChessGame *juego, int rey_blanco);
ChessStatus chess_estado(const ChessGame *juego);
int chess_es_pieza_color(char pieza, int blanco);

#endif
