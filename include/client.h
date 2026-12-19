#ifndef CLIENT_H
#define CLIENT_H

typedef enum{

    MOVE_LEFT,
    MOVE_RIGHT,
    ROTATE_LEFT,
    ROTATE_RIGHT,
    SOFT_DROP,
    QUIT,
    READY

}Action;

void player(WINDOW* window, const Board* board_state, int sock_fd,
            WINDOW* side_window_own, const Player* self,
            WINDOW* side_window_other, const Player* other);

            

#endif