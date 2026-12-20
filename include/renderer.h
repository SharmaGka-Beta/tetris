#ifndef RENDERER_H
#define RENDERER_H

#include <ncurses.h>

#include "../include/board.h"
#include "../include/player.h"

void redraw_window(WINDOW*, const Board* );
void redraw_sidewindow(WINDOW*, const Player*);

void render_initial_menu(WINDOW*, int selected);

void take_input(WINDOW* window, char* buffer, int max_size);

#endif