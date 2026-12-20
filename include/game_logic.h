#ifndef GAME_LOGIC_H
#define GAME_LOGIC_H

#include "board.h"
#include "player.h"
#include "piece.h"
#include <ncurses.h>

typedef struct{

    Board boards[2];
    Player players[2];
    bool game_started;

} GameState;

void convert_piece(Board*);
bool can_fall(Board*);
bool can_right(Board*);
bool can_left(Board*);
void fall(Board*);
int delete_rows(Board*);
void normalize(Piece* piece);
bool can_spawn(Board* board, Piece* piece);
bool spawn_block(Board* board);

bool can_rotate_left(Board*);
bool can_rotate_right(Board*);
void rotate_left(Board*);
void rotate_right(Board*);
void initialize_player(GameState* game, int idx);

void process_board(Player* player, Board* board);

#endif