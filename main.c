#include <ncurses.h>
#include <time.h>
#include <stdlib.h>

#include "include/board.h"
#include "include/piece.h"
#include "include/game_logic.h"
#include "include/renderer.h"


long long get_time_ms() {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);

    return (long long)ts.tv_sec * 1000
         + ts.tv_nsec / 1000000;
}

void initialize_colors(){
    init_pair(1, COLOR_MAGENTA, COLOR_MAGENTA);
    init_pair(2, COLOR_CYAN, COLOR_CYAN);
    init_pair(3, COLOR_YELLOW, COLOR_YELLOW);
    init_pair(4, COLOR_BLUE, COLOR_BLUE);
    init_pair(5, COLOR_RED, COLOR_RED);
    init_pair(6, COLOR_GREEN, COLOR_GREEN);
    init_pair(7, COLOR_WHITE, COLOR_WHITE);
}

int main(){

    srand(time(NULL));

    initscr();
    cbreak();
    noecho();
    curs_set(0);
    keypad(stdscr, TRUE);
    nodelay(stdscr, TRUE);

    start_color();
    use_default_colors();

    initialize_colors();

    Board board = {0};

    WINDOW* window = make_board(&board);

    timeout(50);

    int running = 1;

    long long last_fall = get_time_ms();

    long long curr_fall_time = INITIAL_FALLING_TIME;
    long long fall_time = curr_fall_time;
    bool new_piece = true;

    while(running){

        int ch = getch();

        if(ch == 'q'){
            running = 0;
        }
        else if(ch == KEY_LEFT){
            move_left(&board);
        }
        else if(ch == KEY_RIGHT){
            move_right(&board);
        }
        else if(ch == 'a'){
            rotate_left(&board);
        }
        else if(ch == 'd'){
            rotate_right(&board);
        }

        if (ch == KEY_DOWN) {
            fall_time = FAST_FALLING_TIME;
        } 
        else{
            fall_time = curr_fall_time;
        }

        long long current_time = get_time_ms();

        if (current_time - last_fall >= fall_time){

            if(new_piece){
                if(!spawn_block(&board)){
                    running = 0;
                }
                else{
                    new_piece = false;
                }
            }
            else if(!can_fall(&board)){
                convert_piece(window, &board);
                new_piece = true;
            }
            else{
                fall(window, &board);
            }

            last_fall = current_time;
        }

        redraw_window(window, &board);
    }

    delwin(window);
    endwin();

    return 0;
}