#ifndef GAME_LOGIC_H
#define GAME_LOGIC_H

#include "board.h"

void convert_piece(Board*);
bool can_fall(Board*);
bool can_right(Board*);
bool can_left(Board*);
void fall(Board*);


#endif