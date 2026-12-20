#include <ncurses.h>

#include "../include/board.h"
#include "../include/player.h"
#include "../include/menu.h"
#include <string.h>

void redraw_window(WINDOW* window, const Board* board){
    werase(window);
    box(window, 0, 0);
    draw_board_cells(window, board);
    wrefresh(window);
}

void mvwprintw_centered(WINDOW *window, int y, const char *text, ...){

    char buf[256];
    va_list args;
    va_start(args, text);
    int len = vsnprintf(buf, sizeof(buf), text, args);
    va_end(args);

    if (len < 0) return;
    if (len >= (int)sizeof(buf)) len = (int)sizeof(buf) - 1;

    int max_y, max_x;
    getmaxyx(window, max_y, max_x);
    if (y <= 0 || y >= max_y - 1 || max_x <= 2) return;

    int inner_w = max_x - 2;
    int x = 1 + (inner_w - len) / 2;
    if (x < 1) x = 1;

    mvwprintw(window, y, x, "%.*s", inner_w, buf);
}

void redraw_sidewindow(WINDOW* side_window, const Player* player){
    
    int rows, cols;

    getmaxyx(side_window, rows, cols);
    werase(side_window);
    box(side_window, 0, 0);

    wattron(side_window, A_BOLD);

    mvwprintw_centered(side_window, rows/2 - 1, "Score: %d", player->score);
    mvwprintw_centered(side_window, rows/2, "Level: %d", player->level);
    mvwprintw_centered(side_window, rows/2 + 1, "Combo: %d", player->combo);
    mvwprintw_centered(side_window, rows - 2, "Press q to quit");

    if(player->game_over == -1){
        mvwprintw_centered(side_window, rows - 3, "Press s to start");
    }
    else if(player->game_over == 1){
        mvwprintw_centered(side_window, rows - 4, "GAME OVER!");
        mvwprintw_centered(side_window, rows - 3, "Press r to restart");
    }


    wattroff(side_window, A_BOLD);

    wrefresh(side_window);

}

void render_initial_menu(WINDOW* window, int selected){

    werase(window);
    box(window, 0, 0);

    int middle_row = getmaxy(window)/2;

    const char* options[] = {
        "Host Game",
        "Join Game",
        "Quit"
    };

    wattron(window, A_BOLD);

    mvwprintw_centered(window, middle_row/2, "TETRIS MULTIPLAYER");
    
    for (int i = 0; i < OPTION_COUNT; i++){

        int row = middle_row - 1 + i;

        if (i == selected)
            wattron(window, A_REVERSE);

        mvwprintw_centered(window, row, options[i]);

        if (i == selected)
            wattroff(window, A_REVERSE);
    }
    wattroff(window, A_BOLD);

    wrefresh(window);

}

void take_input(WINDOW* window, char* buffer, int max_size){
    echo();
    curs_set(1);

    int rows = getmaxy(window);

    wattron(window, A_BOLD);
    mvwprintw(window, rows - 2, 1, "Enter server IP: ");
    wrefresh(window);
    wgetnstr(window, buffer, max_size);
    wattroff(window, A_BOLD);

    noecho();
    curs_set(0);
}