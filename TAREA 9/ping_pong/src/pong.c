#include "pong.h"

static int limitar(int valor, int minimo, int maximo) {
    if (valor < minimo) return minimo;
    if (valor > maximo) return maximo;
    return valor;
}

int pong_init(PongGame *game, int width, int height, int winning_score) {
    if (game == 0 || width < 40 || height < 14 || winning_score < 1) {
        return 0;
    }

    game->width = width;
    game->height = height;
    game->paddle_height = height >= 22 ? 5 : 3;
    game->paddle_left_y = (height - game->paddle_height) / 2;
    game->paddle_right_y = game->paddle_left_y;
    game->ball_x = width / 2;
    game->ball_y = height / 2;
    game->ball_dx = 1;
    game->ball_dy = 1;
    game->score_left = 0;
    game->score_right = 0;
    game->winning_score = winning_score;
    return 1;
}

void pong_move_paddle(PongGame *game, int player, int direction) {
    int *position;
    if (game == 0 || (player != 0 && player != 1) || direction == 0) return;

    position = player == 0 ? &game->paddle_left_y : &game->paddle_right_y;
    *position = limitar(*position + (direction > 0 ? 1 : -1), 1,
                        game->height - game->paddle_height - 1);
}

static int pelota_toca_paleta(const PongGame *game, int y, int paleta_y) {
    return y >= paleta_y && y < paleta_y + game->paddle_height;
}

static void reiniciar_pelota(PongGame *game, int hacia_izquierda) {
    game->ball_x = game->width / 2;
    game->ball_y = game->height / 2;
    game->ball_dx = hacia_izquierda ? -1 : 1;
    game->ball_dy = 1;
}

void pong_tick(PongGame *game) {
    int siguiente_x;
    int siguiente_y;
    int paleta_izquierda = 2;
    int paleta_derecha;

    if (game == 0 || pong_is_over(game)) return;
    paleta_derecha = game->width - 3;
    siguiente_x = game->ball_x + game->ball_dx;
    siguiente_y = game->ball_y + game->ball_dy;

    if (siguiente_y <= 1) {
        game->ball_dy = 1;
        siguiente_y = 2;
    } else if (siguiente_y >= game->height - 2) {
        game->ball_dy = -1;
        siguiente_y = game->height - 3;
    }

    if (game->ball_dx < 0 && siguiente_x == paleta_izquierda &&
        pelota_toca_paleta(game, siguiente_y, game->paddle_left_y)) {
        game->ball_dx = 1;
    } else if (game->ball_dx > 0 && siguiente_x == paleta_derecha &&
               pelota_toca_paleta(game, siguiente_y, game->paddle_right_y)) {
        game->ball_dx = -1;
    }

    game->ball_x = siguiente_x;
    game->ball_y = siguiente_y;

    if (game->ball_x < 1) {
        ++game->score_right;
        reiniciar_pelota(game, 1);
    } else if (game->ball_x > game->width - 2) {
        ++game->score_left;
        reiniciar_pelota(game, 0);
    }
}

int pong_is_over(const PongGame *game) {
    return game != 0 &&
           (game->score_left >= game->winning_score ||
            game->score_right >= game->winning_score);
}

int pong_winner(const PongGame *game) {
    if (!pong_is_over(game)) return -1;
    return game->score_left > game->score_right ? 0 : 1;
}
