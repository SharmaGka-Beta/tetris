#ifndef PIECE_H
#define PIECE_H

#include "constants.h"
#include "board.h"

typedef enum{
    PIECE_T,
    PIECE_I,
    PIECE_O,
    PIECE_J,
    PIECE_Z,
    PIECE_S,
    PIECE_L

} PieceType;

typedef struct{
    int shape[PIECE_SIZE][PIECE_SIZE];
    int row;
    int col;
    int color;
} Piece;

void rotate_piece(Piece*);
void init_piece(Piece*, PieceType);
Piece generate_piece();
void move_left(Board*);
void move_right(Board*);

#endif