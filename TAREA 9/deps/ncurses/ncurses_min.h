#ifndef NCURSES_MIN_H
#define NCURSES_MIN_H

/* Subconjunto de la API ncurses usado por los dos juegos. */
typedef struct _win_st WINDOW;
typedef unsigned long chtype;

#define ERR (-1)
#define OK 0
#define TRUE 1
#define FALSE 0
#define KEY_DOWN 0x102
#define KEY_UP 0x103
#define KEY_LEFT 0x104
#define KEY_RIGHT 0x105
#define KEY_ENTER 0x157

extern WINDOW *initscr(void);
extern int endwin(void);
extern int cbreak(void);
extern int noecho(void);
extern int keypad(WINDOW *window, int enabled);
extern int nodelay(WINDOW *window, int enabled);
extern int curs_set(int visibility);
extern int getmaxx(WINDOW *window);
extern int getmaxy(WINDOW *window);
extern int werase(WINDOW *window);
extern int wrefresh(WINDOW *window);
extern int wgetch(WINDOW *window);
extern int mvwaddch(WINDOW *window, int row, int column, chtype character);
extern int mvwaddstr(WINDOW *window, int row, int column, const char *text);
extern int mvwprintw(WINDOW *window, int row, int column, const char *format, ...);

#endif
