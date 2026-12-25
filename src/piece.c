#include <stdlib.h>
#include <string.h>

#include "../include/game_logic.h"
#include "../include/board.h"
#include "../include/piece.h"
#include "../include/constants.h"

static const int T_SHAPE[PIECE_SIZE][PIECE_SIZE] = {{0, 1, 0, 0},
                                                    {1, 1, 1, 0},
                                                    {0, 0, 0, 0},
                                                    {0, 0, 0, 0}};

static const int I_SHAPE[PIECE_SIZE][PIECE_SIZE] = {{1, 0, 0, 0},
                                                    {1, 0, 0, 0},
                                                    {1, 0, 0, 0},
                                                    {1, 0, 0, 0}};

static const int O_SHAPE[PIECE_SIZE][PIECE_SIZE] = {{1, 1, 0, 0},
                                                    {1, 1, 0, 0},
                                                    {0, 0, 0, 0},
                                                    {0, 0, 0, 0}};

static const int J_SHAPE[PIECE_SIZE][PIECE_SIZE] = {{0, 1, 0, 0},
                                                    {0, 1, 0, 0},
                                                    {1, 1, 0, 0},
                                                    {0, 0, 0, 0}};

static const int Z_SHAPE[PIECE_SIZE][PIECE_SIZE] = {{1, 1, 0, 0},
                                                    {0, 1, 1, 0},
                                                    {0, 0, 0, 0},
                                                    {0, 0, 0, 0}};

static const int S_SHAPE[PIECE_SIZE][PIECE_SIZE] = {{0, 1, 1, 0},
                                                    {1, 1, 0, 0},
                                                    {0, 0, 0, 0},
                                                    {0, 0, 0, 0}};

static const int L_SHAPE[PIECE_SIZE][PIECE_SIZE] = {{0, 1, 0, 0},
                                                    {0, 1, 0, 0},
                                                    {0, 1, 1, 0},
                                                    {0, 0, 0, 0}};


void rotate_piece(Piece* piece){
    
    int temp[PIECE_SIZE][PIECE_SIZE] = {0};

    for(int row = 0; row < PIECE_SIZE; row++){
        for(int col = 0; col < PIECE_SIZE; col++){
            temp[col][PIECE_SIZE - 1 - row] = piece->shape[row][col];
        }
    }
    memcpy(piece -> shape, temp, sizeof(piece->shape));
}

void init_piece(Piece* piece, PieceType type){

    switch (type){
        case PIECE_T:
            memcpy(piece -> shape, T_SHAPE, sizeof(piece->shape));
            piece->color = PIECE_T + 1;
            break;

        case PIECE_I:
            memcpy(piece -> shape, I_SHAPE, sizeof(piece->shape));
            piece->color = PIECE_I + 1;
            break;

        case PIECE_O:
            memcpy(piece -> shape, O_SHAPE, sizeof(piece->shape));
            piece->color = PIECE_O + 1;
            break;

        case PIECE_J:
            memcpy(piece -> shape, J_SHAPE, sizeof(piece->shape));
            piece->color = PIECE_J + 1;
            break;

        case PIECE_Z:
            memcpy(piece -> shape, Z_SHAPE, sizeof(piece->shape));
            piece->color = PIECE_Z + 1;
            break;

        case PIECE_S:
            memcpy(piece -> shape, S_SHAPE, sizeof(piece->shape));
            piece->color = PIECE_S + 1;
            break;

        case PIECE_L:
            memcpy(piece -> shape, L_SHAPE, sizeof(piece->shape));
            piece->color = PIECE_L + 1;
            break;
    }
}

Piece generate_piece(unsigned int* rng){
    
    PieceType type = rand_r(rng) % 7;
    
    Piece piece;
    init_piece(&piece, type);

    int rotations = rand_r(rng) % 4;

    for(int i = 0; i < rotations; i++){
        rotate_piece(&piece);
    }

    return piece;
}

void move_left(Board* board){

    if(!can_left(board)){
        return;
    }
    for(int i = 0; i < BOARD_LOGICAL_ROWS; i++){
        for(int j = 0; j < BOARD_LOGICAL_COLS; j++){

            if(board->cells[i][j] != 1){
                continue;
            }
            board->cells[i][j-1] = 1;
            board->cells[i][j] = 0;

            board->colors[i][j-1] = board->colors[i][j];
            board->colors[i][j] = 0;
        }
    }
}

void move_right(Board* board){

    if(!can_right(board)){
        return;
    }
    for(int i = 0; i < BOARD_LOGICAL_ROWS; i++){
        for(int j = BOARD_LOGICAL_COLS - 1; j >= 0; j--){

            if(board->cells[i][j] != 1){
                continue;
            }
            board->cells[i][j+1] = 1;
            board->cells[i][j] = 0;

            board->colors[i][j+1] = board->colors[i][j];
            board->colors[i][j] = 0;
        }
    }
}