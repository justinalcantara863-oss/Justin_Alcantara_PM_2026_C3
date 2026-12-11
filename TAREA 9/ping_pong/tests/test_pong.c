#include "../src/pong.h"

#include <assert.h>

int main(void) {
    PongGame game;

    assert(!pong_init(&game, 20, 10, 7));
    assert(pong_init(&game, 60, 24, 7));
    assert(game.score_left == 0 && game.score_right == 0);
    assert(game.ball_x == 30 && game.ball_y == 12);

    pong_move_paddle(&game, 0, -1);
    assert(game.paddle_left_y == 8);
    for (int i = 0; i < 30; ++i) pong_move_paddle(&game, 0, -1);
    assert(game.paddle_left_y == 1);
    for (int i = 0; i < 30; ++i) pong_move_paddle(&game, 1, 1);
    assert(game.paddle_right_y == 18);

    game.ball_x = 30;
    game.ball_y = 1;
    game.ball_dx = 1;
    game.ball_dy = -1;
    pong_tick(&game);
    assert(game.ball_y == 2 && game.ball_dy == 1);

    game.ball_x = 3;
    game.ball_y = game.paddle_left_y + 1;
    game.ball_dx = -1;
    game.ball_dy = 0;
    pong_tick(&game);
    assert(game.ball_dx == 1);

    game.ball_x = 1;
    game.ball_y = 12;
    game.ball_dx = -1;
    game.ball_dy = 0;
    pong_tick(&game);
    assert(game.score_right == 1);
    assert(game.ball_x == 30 && game.ball_dx == -1);

    game.score_left = 6;
    game.ball_x = 58;
    game.ball_y = 12;
    game.ball_dx = 1;
    game.ball_dy = 0;
    pong_tick(&game);
    assert(game.score_left == 7);
    assert(pong_is_over(&game));
    assert(pong_winner(&game) == 0);
    assert(game.ball_x == 30);

    return 0;
}
