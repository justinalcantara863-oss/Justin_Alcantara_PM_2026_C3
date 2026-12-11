#include "chess.h"

#include <ctype.h>
#include <stdlib.h>

#define PIEZA_VACIA '.'

static int en_tablero(int fila, int columna) {
    return fila >= 0 && fila < 8 && columna >= 0 && columna < 8;
}

static int color_blanco(char pieza) {
    return isupper((unsigned char)pieza) != 0;
}

int chess_es_pieza_color(char pieza, int blanco) {
    if (pieza == PIEZA_VACIA) return 0;
    return color_blanco(pieza) == (blanco != 0);
}

void chess_init(ChessGame *juego) {
    static const char fila_negra[] = "rnbqkbnr";
    static const char fila_blanca[] = "RNBQKBNR";
    if (juego == NULL) return;

    for (int fila = 0; fila < 8; ++fila) {
        for (int columna = 0; columna < 8; ++columna) {
            juego->tablero[fila][columna] = PIEZA_VACIA;
        }
    }
    for (int columna = 0; columna < 8; ++columna) {
        juego->tablero[0][columna] = fila_negra[columna];
        juego->tablero[1][columna] = 'p';
        juego->tablero[6][columna] = 'P';
        juego->tablero[7][columna] = fila_blanca[columna];
    }
    juego->blancas_juegan = 1;
    juego->enroques = CHESS_ENROQUE_BLANCO_CORTO |
                      CHESS_ENROQUE_BLANCO_LARGO |
                      CHESS_ENROQUE_NEGRO_CORTO |
                      CHESS_ENROQUE_NEGRO_LARGO;
    juego->paso_fila = -1;
    juego->paso_columna = -1;
    juego->numero_jugada = 1;
}

static int camino_libre(const ChessGame *juego, int fila, int columna,
                        int destino_fila, int destino_columna) {
    int paso_fila = (destino_fila > fila) - (destino_fila < fila);
    int paso_columna = (destino_columna > columna) -
                       (destino_columna < columna);

    fila += paso_fila;
    columna += paso_columna;
    while (fila != destino_fila || columna != destino_columna) {
        if (juego->tablero[fila][columna] != PIEZA_VACIA) return 0;
        fila += paso_fila;
        columna += paso_columna;
    }
    return 1;
}

static int pieza_ataca(const ChessGame *juego, int fila, int columna,
                       int destino_fila, int destino_columna) {
    char pieza = juego->tablero[fila][columna];
    int df = destino_fila - fila;
    int dc = destino_columna - columna;
    int adf = abs(df);
    int adc = abs(dc);

    switch ((char)tolower((unsigned char)pieza)) {
    case 'p':
        return df == (color_blanco(pieza) ? -1 : 1) && adc == 1;
    case 'n':
        return (adf == 1 && adc == 2) || (adf == 2 && adc == 1);
    case 'k':
        return adf <= 1 && adc <= 1 && (adf != 0 || adc != 0);
    case 'b':
        return adf == adc && adf != 0 &&
               camino_libre(juego, fila, columna, destino_fila, destino_columna);
    case 'r':
        return ((df == 0) != (dc == 0)) &&
               camino_libre(juego, fila, columna, destino_fila, destino_columna);
    case 'q':
        return ((adf == adc && adf != 0) || ((df == 0) != (dc == 0))) &&
               camino_libre(juego, fila, columna, destino_fila, destino_columna);
    default:
        return 0;
    }
}

int chess_casilla_atacada(const ChessGame *juego, int fila, int columna,
                          int atacan_blancas) {
    if (juego == NULL || !en_tablero(fila, columna)) return 0;

    for (int desde_fila = 0; desde_fila < 8; ++desde_fila) {
        for (int desde_columna = 0; desde_columna < 8; ++desde_columna) {
            char pieza = juego->tablero[desde_fila][desde_columna];
            if (pieza != PIEZA_VACIA && color_blanco(pieza) == (atacan_blancas != 0) &&
                pieza_ataca(juego, desde_fila, desde_columna, fila, columna)) {
                return 1;
            }
        }
    }
    return 0;
}

int chess_rey_en_jaque(const ChessGame *juego, int rey_blanco) {
    char rey = rey_blanco ? 'K' : 'k';
    if (juego == NULL) return 1;

    for (int fila = 0; fila < 8; ++fila) {
        for (int columna = 0; columna < 8; ++columna) {
            if (juego->tablero[fila][columna] == rey) {
                return chess_casilla_atacada(juego, fila, columna, !rey_blanco);
            }
        }
    }
    return 1;
}

static int promocion_valida(char pieza, int blancas, int destino_fila,
                            char promocion) {
    int ultima = blancas ? 0 : 7;
    char eleccion = (char)toupper((unsigned char)promocion);
    if ((char)tolower((unsigned char)pieza) != 'p') return promocion == '\0';
    if (destino_fila == ultima) {
        return eleccion == 'Q' || eleccion == 'R' ||
               eleccion == 'B' || eleccion == 'N';
    }
    return promocion == '\0';
}

static int enroque_legal(const ChessGame *juego, ChessMove movimiento,
                         int blancas) {
    int fila = blancas ? 7 : 0;
    int rey_lado = movimiento.hasta_columna == 6;
    unsigned int permiso;
    int torre_columna = rey_lado ? 7 : 0;
    int casillas[] = {rey_lado ? 5 : 1, rey_lado ? 6 : 2,
                      rey_lado ? 5 : 3};
    int cantidad_vacias = rey_lado ? 2 : 3;
    char torre = blancas ? 'R' : 'r';
    ChessGame transito = *juego;

    if (movimiento.desde_fila != fila || movimiento.desde_columna != 4 ||
        movimiento.hasta_fila != fila ||
        (movimiento.hasta_columna != 2 && movimiento.hasta_columna != 6)) {
        return 0;
    }
    permiso = blancas
                  ? (rey_lado ? CHESS_ENROQUE_BLANCO_CORTO
                              : CHESS_ENROQUE_BLANCO_LARGO)
                  : (rey_lado ? CHESS_ENROQUE_NEGRO_CORTO
                              : CHESS_ENROQUE_NEGRO_LARGO);
    if ((juego->enroques & permiso) == 0 ||
        juego->tablero[fila][torre_columna] != torre ||
        chess_rey_en_jaque(juego, blancas)) {
        return 0;
    }
    for (int i = 0; i < cantidad_vacias; ++i) {
        if (juego->tablero[fila][casillas[i]] != PIEZA_VACIA) return 0;
    }

    transito.tablero[fila][4] = PIEZA_VACIA;
    transito.tablero[fila][rey_lado ? 5 : 3] = blancas ? 'K' : 'k';
    return !chess_casilla_atacada(&transito, fila, rey_lado ? 5 : 3, !blancas);
}

static int movimiento_peon(const ChessGame *juego, ChessMove movimiento,
                           char pieza, int blancas) {
    int direccion = blancas ? -1 : 1;
    int inicio = blancas ? 6 : 1;
    int df = movimiento.hasta_fila - movimiento.desde_fila;
    int dc = movimiento.hasta_columna - movimiento.desde_columna;
    char destino = juego->tablero[movimiento.hasta_fila][movimiento.hasta_columna];

    if (dc == 0 && destino == PIEZA_VACIA) {
        if (df == direccion) return 1;
        if (df == 2 * direccion && movimiento.desde_fila == inicio &&
            juego->tablero[movimiento.desde_fila + direccion]
                          [movimiento.desde_columna] == PIEZA_VACIA) {
            return 1;
        }
    }
    if (abs(dc) == 1 && df == direccion) {
        if (destino != PIEZA_VACIA &&
            !chess_es_pieza_color(destino, blancas)) return 1;
        if (destino == PIEZA_VACIA && movimiento.hasta_fila == juego->paso_fila &&
            movimiento.hasta_columna == juego->paso_columna) {
            return juego->tablero[movimiento.hasta_fila - direccion]
                                 [movimiento.hasta_columna] ==
                   (blancas ? 'p' : 'P');
        }
    }
    (void)pieza;
    return 0;
}

static int movimiento_pseudo_legal(const ChessGame *juego,
                                   ChessMove movimiento) {
    char pieza = juego->tablero[movimiento.desde_fila][movimiento.desde_columna];
    char destino = juego->tablero[movimiento.hasta_fila][movimiento.hasta_columna];
    int blancas = juego->blancas_juegan;
    int df = movimiento.hasta_fila - movimiento.desde_fila;
    int dc = movimiento.hasta_columna - movimiento.desde_columna;
    int adf = abs(df);
    int adc = abs(dc);

    if (pieza == PIEZA_VACIA || chess_es_pieza_color(pieza, !blancas) ||
        chess_es_pieza_color(destino, blancas) || tolower((unsigned char)destino) == 'k') {
        return 0;
    }
    if (!promocion_valida(pieza, blancas, movimiento.hasta_fila,
                          movimiento.promocion)) return 0;

    switch ((char)tolower((unsigned char)pieza)) {
    case 'p':
        return movimiento_peon(juego, movimiento, pieza, blancas);
    case 'n':
        return (adf == 1 && adc == 2) || (adf == 2 && adc == 1);
    case 'b':
        return adf == adc && adf != 0 &&
               camino_libre(juego, movimiento.desde_fila,
                            movimiento.desde_columna, movimiento.hasta_fila,
                            movimiento.hasta_columna);
    case 'r':
        return ((df == 0) != (dc == 0)) &&
               camino_libre(juego, movimiento.desde_fila,
                            movimiento.desde_columna, movimiento.hasta_fila,
                            movimiento.hasta_columna);
    case 'q':
        return ((adf == adc && adf != 0) || ((df == 0) != (dc == 0))) &&
               camino_libre(juego, movimiento.desde_fila,
                            movimiento.desde_columna, movimiento.hasta_fila,
                            movimiento.hasta_columna);
    case 'k':
        if (adf <= 1 && adc <= 1 && (adf != 0 || adc != 0)) return 1;
        if (adf == 0 && adc == 2) return enroque_legal(juego, movimiento, blancas);
        return 0;
    default:
        return 0;
    }
}

static void quitar_permiso_torre(ChessGame *juego, int fila, int columna) {
    if (fila == 7 && columna == 0) juego->enroques &= ~CHESS_ENROQUE_BLANCO_LARGO;
    if (fila == 7 && columna == 7) juego->enroques &= ~CHESS_ENROQUE_BLANCO_CORTO;
    if (fila == 0 && columna == 0) juego->enroques &= ~CHESS_ENROQUE_NEGRO_LARGO;
    if (fila == 0 && columna == 7) juego->enroques &= ~CHESS_ENROQUE_NEGRO_CORTO;
}

static void aplicar_sin_validar(ChessGame *juego, ChessMove movimiento) {
    char pieza = juego->tablero[movimiento.desde_fila][movimiento.desde_columna];
    char capturada = juego->tablero[movimiento.hasta_fila][movimiento.hasta_columna];
    int blancas = color_blanco(pieza);
    int enroque = (char)tolower((unsigned char)pieza) == 'k' &&
                  abs(movimiento.hasta_columna - movimiento.desde_columna) == 2;
    int paso_al_pasar = (char)tolower((unsigned char)pieza) == 'p' &&
                        movimiento.desde_columna != movimiento.hasta_columna &&
                        capturada == PIEZA_VACIA;

    if ((char)tolower((unsigned char)capturada) == 'r') {
        quitar_permiso_torre(juego, movimiento.hasta_fila,
                             movimiento.hasta_columna);
    }
    if ((char)tolower((unsigned char)pieza) == 'r') {
        quitar_permiso_torre(juego, movimiento.desde_fila,
                             movimiento.desde_columna);
    }
    if ((char)tolower((unsigned char)pieza) == 'k') {
        if (blancas) {
            juego->enroques &= ~(CHESS_ENROQUE_BLANCO_CORTO |
                                 CHESS_ENROQUE_BLANCO_LARGO);
        } else {
            juego->enroques &= ~(CHESS_ENROQUE_NEGRO_CORTO |
                                 CHESS_ENROQUE_NEGRO_LARGO);
        }
    }

    if (paso_al_pasar) {
        juego->tablero[movimiento.hasta_fila + (blancas ? 1 : -1)]
                      [movimiento.hasta_columna] = PIEZA_VACIA;
    }
    juego->tablero[movimiento.desde_fila][movimiento.desde_columna] = PIEZA_VACIA;
    juego->tablero[movimiento.hasta_fila][movimiento.hasta_columna] = pieza;

    if (enroque) {
        int fila = movimiento.desde_fila;
        int torre_desde = movimiento.hasta_columna == 6 ? 7 : 0;
        int torre_hasta = movimiento.hasta_columna == 6 ? 5 : 3;
        juego->tablero[fila][torre_hasta] = juego->tablero[fila][torre_desde];
        juego->tablero[fila][torre_desde] = PIEZA_VACIA;
    }

    if ((char)tolower((unsigned char)pieza) == 'p' &&
        (movimiento.hasta_fila == 0 || movimiento.hasta_fila == 7)) {
        char eleccion = movimiento.promocion == '\0'
                            ? 'Q'
                            : (char)toupper((unsigned char)movimiento.promocion);
        juego->tablero[movimiento.hasta_fila][movimiento.hasta_columna] =
            blancas ? eleccion : (char)tolower((unsigned char)eleccion);
    }

    juego->paso_fila = -1;
    juego->paso_columna = -1;
    if ((char)tolower((unsigned char)pieza) == 'p' &&
        abs(movimiento.hasta_fila - movimiento.desde_fila) == 2) {
        juego->paso_fila = (movimiento.hasta_fila + movimiento.desde_fila) / 2;
        juego->paso_columna = movimiento.desde_columna;
    }
    if (!blancas) ++juego->numero_jugada;
    juego->blancas_juegan = !blancas;
}

int chess_es_movimiento_legal(const ChessGame *juego, ChessMove movimiento) {
    ChessGame simulacion;
    int blancas;

    if (juego == NULL || !en_tablero(movimiento.desde_fila,
                                     movimiento.desde_columna) ||
        !en_tablero(movimiento.hasta_fila, movimiento.hasta_columna) ||
        (movimiento.desde_fila == movimiento.hasta_fila &&
         movimiento.desde_columna == movimiento.hasta_columna)) {
        return 0;
    }
    blancas = juego->blancas_juegan;
    if (!movimiento_pseudo_legal(juego, movimiento)) return 0;

    simulacion = *juego;
    aplicar_sin_validar(&simulacion, movimiento);
    return !chess_rey_en_jaque(&simulacion, blancas);
}

int chess_mover(ChessGame *juego, ChessMove movimiento) {
    if (!chess_es_movimiento_legal(juego, movimiento)) return 0;
    aplicar_sin_validar(juego, movimiento);
    return 1;
}

static int existe_movimiento_legal(const ChessGame *juego) {
    ChessMove movimiento = {0, 0, 0, 0, '\0'};
    for (int fila = 0; fila < 8; ++fila) {
        for (int columna = 0; columna < 8; ++columna) {
            if (!chess_es_pieza_color(juego->tablero[fila][columna],
                                      juego->blancas_juegan)) continue;
            movimiento.desde_fila = fila;
            movimiento.desde_columna = columna;
            for (int destino_fila = 0; destino_fila < 8; ++destino_fila) {
                for (int destino_columna = 0; destino_columna < 8;
                     ++destino_columna) {
                    movimiento.hasta_fila = destino_fila;
                    movimiento.hasta_columna = destino_columna;
                    char pieza = juego->tablero[fila][columna];
                    int ultima_fila = juego->blancas_juegan ? 0 : 7;
                    movimiento.promocion =
                        ((char)tolower((unsigned char)pieza) == 'p' &&
                         destino_fila == ultima_fila)
                            ? 'Q'
                            : '\0';
                    if (chess_es_movimiento_legal(juego, movimiento)) return 1;
                }
            }
        }
    }
    return 0;
}

ChessStatus chess_estado(const ChessGame *juego) {
    int jaque;
    if (juego == NULL) return CHESS_AHOGADO;
    jaque = chess_rey_en_jaque(juego, juego->blancas_juegan);
    if (existe_movimiento_legal(juego)) return jaque ? CHESS_JAQUE : CHESS_EN_CURSO;
    return jaque ? CHESS_JAQUE_MATE : CHESS_AHOGADO;
}
