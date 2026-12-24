#ifndef BOARD_H
#define BOARD_H

#include <ncurses.h>

#include "constants.h"

typedef struct{
    int cells[BOARD_LOGICAL_ROWS][BOARD_LOGICAL_COLS];
    int colors[BOARD_LOGICAL_ROWS][BOARD_LOGICAL_COLS];
    unsigned int rng;
}Board;

typedef struct{

    int board_rows_count;
    int board_cols_count;
    int board_rows_start;
    int board_cols_start;

}Dimensions;

void draw_cell(WINDOW*, int, int, int, int);
WINDOW* draw_board_window();
void draw_board_cells(WINDOW* window, const Board*);
WINDOW* make_board(Board*);
Dimensions get_window_dimensions(int total_rows, int total_cols);

#endif