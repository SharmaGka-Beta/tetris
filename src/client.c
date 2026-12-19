#include <ncurses.h>

#include "../include/board.h"
#include "../include/renderer.h"
#include "../include/player.h"
#include "../include/client.h"
#include "../include/connection.h"


void player(WINDOW* window, const Board* board_state, int socket_fd,
            WINDOW* side_window_own, const Player* self,
            WINDOW* side_window_other, const Player* other){

    redraw_window(window, board_state);
    redraw_sidewindow(side_window_own, self);
    redraw_sidewindow(side_window_other, other);

    int ch = getch();

    Action action;

    switch(ch){

        case 'q':
            action = QUIT;
            break;
        case 'r':
            action = READY;
            break;
        case 'a':
            action = ROTATE_LEFT;
            break;
        case 'd':
            action = ROTATE_RIGHT;
            break;
        case KEY_LEFT:
            action = MOVE_LEFT;
            break;
        case KEY_RIGHT:
            action = MOVE_RIGHT;
            break;
        default:
            return;
    }
    send_all(socket_fd, &action, sizeof(action));

}
