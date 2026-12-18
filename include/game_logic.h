#ifndef GAME_LOGIC_H
#define GAME_LOGIC_H

#include "board.h"
#include <ncurses.h>

void convert_piece(WINDOW*, Board*);
bool can_fall(Board*);
bool can_right(Board*);
bool can_left(Board*);
void fall(WINDOW*, Board*);
void delete_rows(WINDOW*, Board*);
void normalize(Piece* piece);
bool can_spawn(Board* board, Piece* piece);
bool spawn_block(Board* board);

bool can_rotate_left(Board*);
bool can_rotate_right(Board*);
void rotate_left(Board*);
void rotate_right(Board*);


#endif