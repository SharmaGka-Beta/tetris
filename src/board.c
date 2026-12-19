#include <ncurses.h>
#include "../include/constants.h"
#include "../include/board.h"

void draw_cell(WINDOW* window, int logical_row, int logical_col, int cell_state, int color){

    if(cell_state == 0){
        return;
    }

    int terminal_row = logical_row * TERMINAL_ROWS_PER_LOGICAL + 1;
    int terminal_col = logical_col * TERMINAL_COLS_PER_LOGICAL + 1;


    wattron(window, COLOR_PAIR(color));

    for (int i = 0; i < TERMINAL_ROWS_PER_LOGICAL; i++) {
        mvwprintw(window, terminal_row + i, terminal_col, "%*s", TERMINAL_COLS_PER_LOGICAL, "");
    }

    wattroff(window, COLOR_PAIR(color));
}


WINDOW* draw_board_window(){

    int total_rows, total_cols;

    getmaxyx(stdscr, total_rows, total_cols);

    int board_rows = BOARD_LOGICAL_ROWS*TERMINAL_ROWS_PER_LOGICAL + 2;
    int board_cols = BOARD_LOGICAL_COLS*TERMINAL_COLS_PER_LOGICAL + 2;

    int board_start_row = (total_rows - board_rows)/2;
    int board_start_col = (total_cols - board_cols)/2;
    
    WINDOW* window = newwin(board_rows, board_cols, board_start_row, board_start_col);
    box(window, 0, 0);

    refresh();
    wrefresh(window);

    return window;
}

void draw_board_cells(WINDOW* window, const Board* board){

    for(int logical_row = 0; logical_row < BOARD_LOGICAL_ROWS; logical_row++){
        for(int logical_col = 0; logical_col < BOARD_LOGICAL_COLS; logical_col++){
            draw_cell(window, logical_row, logical_col, board->cells[logical_row][logical_col], board->colors[logical_row][logical_col]);
        }
    }
    wrefresh(window);
}

WINDOW* make_board(Board* board){


    WINDOW* window = draw_board_window();
    draw_board_cells(window, board);

    return window;
}
