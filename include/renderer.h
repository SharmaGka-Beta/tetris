#ifndef RENDERER_H
#define RENDERER_H

#include <ncurses.h>

#include "../include/board.h"
#include "../include/player.h"
#include "../include/server.h"

void redraw_window(WINDOW*, const Board* );
void redraw_sidewindow(WINDOW*, const Player*, int other);

void render_initial_menu(WINDOW*, int selected);

void take_input(WINDOW* window, char* buffer, int max_size);
void hosting_window(WINDOW* main_window, WINDOW* side_window_self, WINDOW* side_window_other, ServerState* server_state);
void render_main_game(ServerState* server, int idx_self, int idx_other, WINDOW* window_self, WINDOW* window_other, WINDOW* main_game);
void render_game(WINDOW* main_window_self, WINDOW* main_window_other, WINDOW* side_window_self, WINDOW* side_window_other, ClientState* client_state)

typedef struct{

    WINDOW* board_self;
    WINDOW* board_other;
    WINDOW* side_window_self;
    WINDOW* side_window_other;

} Windows;
#endif