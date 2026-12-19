#ifndef RENDERER_H
#define RENDERER_H

#include <ncurses.h>

#include "../include/board.h"
#include "../include/player.h"

void redraw_window(WINDOW* window, const Board* );
void redraw_sidewindow(WINDOW*, const Player*);

#endif