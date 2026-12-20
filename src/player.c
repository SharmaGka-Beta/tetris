#include "../include/game_logic.h"
#include "../include/player.h"
#include "../include/board.h"

void initialize_player(GameState* game, int idx){

    Player p1 = {0};
    p1.level = 1;
    game -> players[0] = p1;

    Board b1 = {0};
    game -> boards[0] = b1;
}