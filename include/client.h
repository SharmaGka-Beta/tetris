#ifndef CLIENT_H
#define CLIENT_H

#include <ncurses.h>
#include "board.h"
#include "player.h"

typedef enum{
    MOVE_LEFT,
    MOVE_RIGHT,
    ROTATE_LEFT,
    ROTATE_RIGHT,
    SOFT_DROP,
    QUIT,
    READY

}Action;

typedef enum{
    PLAYER,
    SPECTATOR
}ClientRole;


typedef struct{
    int client_fd;
    ClientRole role;
}Client;

void player(WINDOW* window, const Board* board_state, int sock_fd,
            WINDOW* side_window_own, const Player* self,
            WINDOW* side_window_other, const Player* other);

            

#endif