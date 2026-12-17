#ifndef PIECE_H
#define PIECE_H

#include "constants.h"

typedef struct{
    int shape[PIECE_SIZE][PIECE_SIZE];
    int row;
    int col;
    int color;
} Piece;



#endif