#include <ncurses.h>
#include "../include/constants.h"
#include "../include/board.h"

void draw_cell(WINDOW* window, int logical_row, int logical_col, int cell_state){

    int terminal_row = logical_row * TERMINAL_ROWS_PER_LOGICAL + 1;
    int terminal_col = logical_col * TERMINAL_COLS_PER_LOGICAL + 1;

    if(cell_state == 0){
        mvwprintw(window, terminal_row, terminal_col, "0"); //temporary variable
    }
    else if(cell_state == 1){
        mvwprintw(window, terminal_row, terminal_col, "1"); //temporary variable
    }
}

void draw_board_grid(WINDOW* window){

    for(int row = 1; row < BOARD_LOGICAL_ROWS; row++){

        int y = row*TERMINAL_ROWS_PER_LOGICAL + 1;
        mvwhline(window, y, 1, ACS_HLINE, BOARD_LOGICAL_COLS*TERMINAL_COLS_PER_LOGICAL);
    }

    for (int col = 1; col < BOARD_LOGICAL_COLS; col++) {

        int x = 1 + col * TERMINAL_COLS_PER_LOGICAL;
        mvwvline(window, 1, x, ACS_VLINE, BOARD_LOGICAL_ROWS*TERMINAL_ROWS_PER_LOGICAL);
    }

    for (int row = 1; row < BOARD_LOGICAL_ROWS; row++) {
        for (int col = 1; col < BOARD_LOGICAL_COLS; col++) {

            int y = 1 + row * TERMINAL_ROWS_PER_LOGICAL;
            int x = 1 + col * TERMINAL_COLS_PER_LOGICAL;

            mvwaddch(window, y, x, ACS_PLUS);
        }
    }
    wrefresh(window);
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

void draw_board_cells(WINDOW* window, Board* board){

    for(int logical_row = 0; logical_row < BOARD_LOGICAL_ROWS; logical_row++){
        for(int logical_col = 0; logical_col < BOARD_LOGICAL_COLS; logical_col++){
            draw_cell(window, logical_row, logical_col, board->cells[logical_row][logical_col]);
        }
    }
    wrefresh(window);
}

WINDOW* make_board(){

    Board board1 = {0};

    WINDOW* window = draw_board_window();
    draw_board_grid(window);
    draw_board_cells(window, &board1);

    return window;
}
