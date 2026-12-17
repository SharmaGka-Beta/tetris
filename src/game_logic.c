#include "../include/board.h"
#include "../include/piece.h"

//0 - empty
//1 - falling
//2 - stopped

void convert_piece(Board* board){

    for(int i = 0; i < BOARD_LOGICAL_ROWS; i++){
        for(int j = 0; j < BOARD_LOGICAL_COLS; j++){
            if(board -> cells[i][j] == 1){
                board -> cells[i][j] = 2;
            }
        }
    }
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

void fall(Board* board){

    if(!can_fall(board)){
        convert_piece(board);
        return;
    }

    for(int i = BOARD_LOGICAL_ROWS - 1; i >= 0; i--){
        for(int j = BOARD_LOGICAL_COLS - 1; j >= 0; j--){

            if(board->cells[i][j] != 1){
                continue;
            }
            board->cells[i+1][j] = 1;
            board->cells[i][j] = 0;
        }
    }    
}