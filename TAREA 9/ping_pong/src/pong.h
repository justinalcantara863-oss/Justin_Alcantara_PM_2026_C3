#ifndef PONG_H
#define PONG_H

typedef struct {
    int width;
    int height;
    int paddle_height;
    int paddle_left_y;
    int paddle_right_y;
    int ball_x;
    int ball_y;
    int ball_dx;
    int ball_dy;
    int score_left;
    int score_right;
    int winning_score;
} PongGame;

int pong_init(PongGame *game, int width, int height, int winning_score);
void pong_move_paddle(PongGame *game, int player, int direction);
void pong_tick(PongGame *game);
int pong_is_over(const PongGame *game);
int pong_winner(const PongGame *game);

#endif
