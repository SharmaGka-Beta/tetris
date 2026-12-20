#ifndef PLAYER_H
#define PLAYER_H

#include "board.h"

typedef struct{

    int score;
    int level;
    int combo;
    int game_over;
    bool ready;

}Player;

typedef struct{
    
    Board board;
    Player self;
    Player other;

}PlayerGameState;

#endif