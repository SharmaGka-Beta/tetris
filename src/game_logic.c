#include "../include/board.h"
#include "../include/piece.h"
#include "../include/renderer.h"
#include "../include/game_logic.h"

//0 - empty
//1 - falling
//2 - stopped

void convert_piece(WINDOW* window, Board* board){

    for(int i = 0; i < BOARD_LOGICAL_ROWS; i++){
        for(int j = 0; j < BOARD_LOGICAL_COLS; j++){
            if(board -> cells[i][j] == 1){
                board -> cells[i][j] = 2;
            }
        }
    }
    delete_rows(window, board);
}

bool can_fall(Board* board){

    for (int i = 0; i < BOARD_LOGICAL_ROWS; i++) {
        for (int j = 0; j < BOARD_LOGICAL_COLS; j++) {

            if (board->cells[i][j] != 1){
                continue;
            }

            if (i == BOARD_LOGICAL_ROWS - 1 || board->cells[i + 1][j] == 2){
                return false;
            }
        }
    }
    return true;
}

bool can_right(Board* board){

    for (int i = 0; i < BOARD_LOGICAL_ROWS; i++) {
        for (int j = 0; j < BOARD_LOGICAL_COLS; j++) {

            if (board->cells[i][j] != 1){
                continue;
            }

            if (j == BOARD_LOGICAL_COLS - 1 || board->cells[i][j + 1] == 2){
                return false;
            }
        }
    }
    return true;
}

bool can_left(Board* board){
    for (int i = 0; i < BOARD_LOGICAL_ROWS; i++) {
        for (int j = 0; j < BOARD_LOGICAL_COLS; j++) {

            if (board->cells[i][j] != 1){
                continue;
            }

            if (j == 0 || board->cells[i][j - 1] == 2){
                return false;
            }
        }
    }
    return true;
}

void fall(WINDOW* window, Board* board){

    if(!can_fall(board)){
        convert_piece(window, board);
        return;
    }

    for(int i = BOARD_LOGICAL_ROWS - 1; i >= 0; i--){
        for(int j = BOARD_LOGICAL_COLS - 1; j >= 0; j--){

            if(board->cells[i][j] != 1){
                continue;
            }
            board->cells[i+1][j] = 1;
            board->cells[i][j] = 0;

            board->colors[i+1][j] = board->colors[i][j];
            board->colors[i][j] = 0;

        }
    }    
}

void move_down(WINDOW* window, Board* board, int row){

    for(int i = row; i > 0; i--){
        for(int j = 0; j < BOARD_LOGICAL_COLS; j++){
            board->cells[i][j] = board->cells[i-1][j];
            board->colors[i][j] = board->colors[i-1][j];
        }
    }

    for(int j = 0; j < BOARD_LOGICAL_COLS; j++){
        board->cells[0][j] = 0;
        board->colors[0][j] = 0;
    }
    redraw_window(window, board);
}

void delete_rows(WINDOW* window, Board* board){

    for(int i = BOARD_LOGICAL_ROWS - 1; i >= 0; i--){

        int delete_row = 1;
        for(int j = 0; j < BOARD_LOGICAL_COLS; j++){
            if(board->cells[i][j] != 2){
                delete_row = 0;
                break;
            }
        }
        if(!delete_row){
            continue;
        }
        for(int j = 0; j < BOARD_LOGICAL_COLS; j++){
            board->cells[i][j] = 0;
            board->colors[i][j] = 0;
        } 
        redraw_window(window, board);
        napms(100);
        move_down(window, board, i);
        i++;
    }
}