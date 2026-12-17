#include <ncurses.h>
#include <time.h>

#include "include/board.h"

int main(){

    srand(time(NULL));

    initscr();
    cbreak();
    noecho();
    curs_set(0);

    start_color();
    use_default_colors();

    init_pair(1, COLOR_CYAN, COLOR_CYAN);

    Board board = {0};
    WINDOW* window = make_board(&board);

    while(1){
        int ch = getch();
        if(ch == 'q'){
            break;
        }
    }

    delwin(window);
    endwin();

    return 0;
}