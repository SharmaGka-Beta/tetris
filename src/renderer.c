#include <ncurses.h>

#include "../include/board.h"

void redraw_window(WINDOW* window, Board* board){
    werase(window);
    box(window, 0, 0);
    draw_board_cells(window, board);
    wrefresh(window);
}