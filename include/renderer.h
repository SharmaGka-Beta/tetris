#ifndef RENDERER_H
#define RENDERER_H

#include <ncurses.h>

#include "../include/board.h"

void redraw_window(WINDOW* window, Board* board);
void redraw_sidewindow(WINDOW*, int, int, int, int);

#endif