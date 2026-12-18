#include "../include/board.h"
#include "../include/piece.h"
#include "../include/renderer.h"
#include "../include/game_logic.h"

#include <string.h>

//0 - empty
//1 - falling
//2 - stopped

int convert_piece(WINDOW* window, Board* board){

    for(int i = 0; i < BOARD_LOGICAL_ROWS; i++){
        for(int j = 0; j < BOARD_LOGICAL_COLS; j++){
            if(board -> cells[i][j] == 1){
                board -> cells[i][j] = 2;
            }
        }
    }
    return delete_rows(window, board);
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

int delete_rows(WINDOW* window, Board* board){

    int deleted_rows = 0;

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
        deleted_rows++;
        for(int j = 0; j < BOARD_LOGICAL_COLS; j++){
            board->cells[i][j] = 0;
            board->colors[i][j] = 0;
        } 
        redraw_window(window, board);
        napms(100);
        move_down(window, board, i);
        i++;
    }

    return deleted_rows;
}

void normalize(Piece* piece){

    int temp1[PIECE_SIZE][PIECE_SIZE] = {0};

    int curr = 0;

    for(int i = 0; i < PIECE_SIZE; i++){
        for(int j = 0; j < PIECE_SIZE; j++){
            if(piece -> shape[i][j] == 1){
                memcpy(temp1[curr], piece -> shape[i], sizeof(temp1[curr]));
                curr++;
                break;
            } 
        }
    }
    int temp[PIECE_SIZE][PIECE_SIZE] = {0};

    curr = 0;

    for(int i = 0; i < PIECE_SIZE; i++){
        for(int j = 0; j < PIECE_SIZE; j++){
            if(temp1[j][i] == 1){

                for(int a = 0; a < PIECE_SIZE; a++){
                    temp[a][curr] = temp1[a][i];
                }
                curr++;
                break;
            } 
        }
    }

    memcpy(piece->shape, temp, sizeof(piece->shape));
}

bool can_spawn(Board* board, Piece* piece){
    for(int i = 0; i < PIECE_SIZE; i++){
        for(int j = 0; j < PIECE_SIZE; j++){

            if(piece->shape[i][j] == 0){
                continue;
            }

            if(board->cells[i][j+3] == 2){
                return false;
            }
        }
    }
    return true;
}

bool spawn_block(Board* board){

    Piece piece = generate_piece();

    normalize(&piece);

    if(!can_spawn(board, &piece)){
        return false;
    }

    for(int i = 0; i < PIECE_SIZE; i++){
        for(int j = 0; j < PIECE_SIZE; j++){

            if(piece.shape[i][j] == 0){
                continue;
            }
            board->cells[i][j+3] = piece.shape[i][j];
            board->colors[i][j+3] = piece.color;
            
        }
    }
    return true;

}

bool get_bounds(Board* board, int* min_row, int* min_col, int* max_row, int* max_col){

    *min_row = BOARD_LOGICAL_ROWS;
    *min_col = BOARD_LOGICAL_COLS;
    *max_row = -1;
    *max_col = -1;

    for(int i = BOARD_LOGICAL_ROWS - 1; i >= 0; i--){
        for(int j = BOARD_LOGICAL_COLS - 1; j >= 0; j--){
            if(board->cells[i][j] != 1){
                continue;
            }
            if(i < *min_row){
                *min_row = i;
            }
            if(j < *min_col){
                *min_col = j;
            }
            if(i > *max_row){
                *max_row = i;
            }
            if(j > *max_col){
                *max_col = j;
            }
        }
    }

    if(*max_row == -1){
        return false;
    }
    return true;
}

void build_rotated(Board* board, int min_row, int min_col, int h, int w, int dir, int rotated[w][h]){

    memset(rotated, 0, sizeof(int) * w * h);

    for (int i = 0; i < h; i++) {
        for (int j = 0; j < w; j++) {
            if (board->cells[min_row + i][min_col + j] != 1){
                continue;
            }   

            if (dir == 1){  //left
                rotated[w - 1 - j][i] = 1;
            } 
            else if(dir == 0){ //right
                rotated[j][h - 1 - i] = 1;
            }
        }
    }
}

bool can_rotate(Board* board, int dir){
    int min_row, min_col, max_row, max_col;
    if (!get_bounds(board, &min_row, &min_col, &max_row, &max_col)) {
        return false;
    }

    int h = max_row - min_row + 1;
    int w = max_col - min_col + 1;

    int rotated[w][h];
    build_rotated(board, min_row, min_col, h, w, dir, rotated);

    for (int i = 0; i < w; i++) {
        for (int j = 0; j < h; j++) {
            if (!rotated[i][j]) continue;

            int r = min_row + i;
            int c = min_col + j;

            if (r >= BOARD_LOGICAL_ROWS || c >= BOARD_LOGICAL_COLS)
                return false;

            int cell = board->cells[r][c];
            if (cell != 0 && cell != 1)
                return false;
        }
    }
    return true;
}

void rotate(Board* board, int dir){

    if (!can_rotate(board, dir)){
        return;
    }

    int min_row, min_col, max_row, max_col;
    get_bounds(board, &min_row, &min_col, &max_row, &max_col);

    int h = max_row - min_row + 1;
    int w = max_col - min_col + 1;

    int rotated[w][h];
    build_rotated(board, min_row, min_col, h, w, dir, rotated);

    int piece_color = 0;

    for (int i = min_row; i <= max_row; i++) {
        for (int j = min_col; j <= max_col; j++) {
            if (board->cells[i][j] == 1) {
                board->cells[i][j] = 0;
                piece_color = board->colors[i][j];
                board->colors[i][j] = 0;
            }
        }
    }

    for (int i = 0; i < w; i++) {
        for (int j = 0; j < h; j++) {
            if (rotated[i][j]) {
                board->cells[min_row + i][min_col + j] = 1;
                board->colors[min_row + i][min_col + j] = piece_color;
            }
        }
    }
}

bool can_rotate_left(Board* board){ 
    return can_rotate(board, 1); 
}
bool can_rotate_right(Board* board){ 
    return can_rotate(board, 0); 
}
void rotate_left(Board* board){ 
    rotate(board, 1); 
}
void rotate_right(Board* board){
    rotate(board, 0); 
}