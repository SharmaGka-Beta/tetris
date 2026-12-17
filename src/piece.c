#include "../include/constants.h"
#include "../include/piece.h"
#include <stdlib.h>
#include <string.h>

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
            break;

        case PIECE_I:
            memcpy(piece -> shape, I_SHAPE, sizeof(piece->shape));
            break;

        case PIECE_O:
            memcpy(piece -> shape, O_SHAPE, sizeof(piece->shape));
            break;

        case PIECE_J:
            memcpy(piece -> shape, J_SHAPE, sizeof(piece->shape));
            break;

        case PIECE_Z:
            memcpy(piece -> shape, Z_SHAPE, sizeof(piece->shape));
            break;

        case PIECE_S:
            memcpy(piece -> shape, S_SHAPE, sizeof(piece->shape));
            break;

        case PIECE_L:
            memcpy(piece -> shape, L_SHAPE, sizeof(piece->shape));
            break;
    }
}

Piece generate_piece(){
    
    PieceType type = rand() % 7;
    
    Piece piece;
    init_piece(&piece, type);

    int rotations = rand() % 4;

    for(int i = 0; i < rotations; i++){
        rotate_piece(&piece);
    }

    return piece;
}