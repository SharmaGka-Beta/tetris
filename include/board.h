#ifndef BOARD_H
#define BOARD_H

#include <ncurses.h>
#include "constants.h"

typedef struct{
    int cells[BOARD_LOGICAL_ROWS][BOARD_LOGICAL_COLS];
    int colors[BOARD_LOGICAL_ROWS][BOARD_LOGICAL_COLS];
}Board;

void draw_cell(WINDOW*, int, int, int, int);
WINDOW* draw_board_window();
void draw_board_cells(WINDOW* window, const Board*);
WINDOW* make_board(Board*);

#endif