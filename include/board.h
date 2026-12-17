#ifndef BOARD_H
#define BOARD_H

#include <ncurses.h>

void draw_cell(WINDOW*, int, int);
WINDOW* draw_board_window();
void draw_board_cells(WINDOW* window);
WINDOW* draw_board();

#endif