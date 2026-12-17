#include <ncurses.h>
#include <time.h>
#include <stdlib.h>

#include "include/board.h"
#include "include/piece.h"

void change_piece(WINDOW* window, Board* board){

    werase(window);
    box(window, 0, 0);

    Piece piece = generate_piece();

    for(int i = 0; i < 4; i++){
        for(int j = 0; j < 4; j++){
            board->cells[i+14][j+2] = piece.shape[i][j];
        }
    }
    draw_board_cells(window, board);
}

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
        if(ch == 'c'){
            change_piece(window, &board);
        }
    }

    delwin(window);
    endwin();

    return 0;
}