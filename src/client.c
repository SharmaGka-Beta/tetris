#include <ncurses.h>

#include "../include/board.h"
#include "../include/renderer.h"
#include "../include/player.h"
#include "../include/client.h"
#include "../include/connection.h"


void update_player(WINDOW* window, int server_fd, WINDOW* side_window_own, WINDOW* side_window_other){

    PlayerGameState state;

    int received = receive_all(server_fd, &state, sizeof(state));

    if (received != 1) {
        //error
        return;
    }

    const Board* board_state = &state.board;
    const Player* self = &state.self;
    const Player* other = &state.other;

    redraw_window(window, board_state);
    redraw_sidewindow(side_window_own, self);
    redraw_sidewindow(side_window_other, other);

    int ch = getch();

    Action action;

    switch(ch){

        case 'q':
            action = QUIT;
            break; //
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
    send_all(server_fd, &action, sizeof(action));

    if (send_all(server_fd, &action, sizeof(action)) == -1) {
        // error
        return;
    }

}
