#ifndef PLAYER_H
#define PLAYER_H

#include "board.h"
#include "server.h"

typedef struct{

    int score;
    int level;
    int combo;
    int game_over;
    int cleared_lines;
    bool ready;

    bool new_piece;
    
    long long curr_fall_time;
    long long last_fall;
    long long falling_time;

}Player;

typedef struct{
    
    Board board;
    Player self;
    Player other;
    ServerCondition cond;

}PlayerGameState;

typedef struct{

    Board board1;
    Board board2;
    Player player1;
    Player player2;

}SpectatorGameState;

#endif