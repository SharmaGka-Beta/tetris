#include <ncurses.h>
#include <time.h>
#include <stdlib.h>

#include "include/board.h"
#include "include/piece.h"
#include "include/game_logic.h"

void change_piece(Board* board){

    Piece piece = generate_piece();

    for(int i = 0; i < BOARD_LOGICAL_ROWS; i++){
        for(int j = 0; j < BOARD_LOGICAL_COLS; j++){
            if(board->cells[i][j] == 1){
                board->cells[i][j] = 0;
            }
        }
    }

    for(int i = 0; i < 4; i++){
        for(int j = 0; j < 4; j++){
            board->cells[i+1][j+2] = piece.shape[i][j];
        }
    }
}

long long get_time_ms(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);

    return (long long)ts.tv_sec * 1000
         + ts.tv_nsec / 1000000;
}

void redraw_window(WINDOW* window, Board* board){
    werase(window);
    box(window, 0, 0);
    draw_board_cells(window, board);
    wrefresh(window);
}

int main(){

    srand(time(NULL));

    initscr();
    cbreak();
    noecho();
    curs_set(0);
    keypad(stdscr, TRUE);

    start_color();
    use_default_colors();

    init_pair(1, COLOR_CYAN, COLOR_CYAN);

    Board board = {0};
    WINDOW* window = make_board(&board);

    timeout(50);

    int running = 1;

    long long last_fall = get_time_ms();

    long long curr_fall_time = INITIAL_FALLING_TIME;

    while(running){

        int ch = getch();

        if(ch == 'q'){
            running = 0;
        }
        else if(ch == 'c'){
            change_piece(&board);
        }
        else if(ch == KEY_LEFT){
            move_left(&board);
        }
        else if(ch == KEY_RIGHT){
            move_right(&board);
        }

        long long current_time = get_time_ms();

        if (current_time - last_fall >= curr_fall_time) {
            fall(&board);
            last_fall = current_time;
        }

        redraw_window(window, &board);
    }

    delwin(window);
    endwin();

    return 0;
}