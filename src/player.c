#include "../include/game_logic.h"
#include "../include/player.h"
#include "../include/board.h"

void initialize_player(GameState* game, int idx, unsigned int seed){

    Player p1 = {0};
    p1.level = 1;
    p1.curr_fall_time = INITIAL_FALLING_TIME;
    p1.falling_time = INITIAL_FALLING_TIME;
    game -> players[idx] = p1;

    Board b1 = {0};
    b1.rng = seed;
    game -> boards[idx] = b1;

    game -> game_started = false;
}