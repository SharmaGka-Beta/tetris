#include <sys/socket.h>

#include "../include/client.h"
#include "../include/connection.h"
#include "../include/board.h"
#include "../include/piece.h"
#include "../include/game_logic.h"
#include "../include/player.h"


void handle_player_action(int client_fd, Board* board, Player* self, Player* other){

    Action action;

    while(1){

        int received = receive_all(client_fd, &action, sizeof(action));

        if (received == 0) {
            //player disconnected
            break;
        }

        if (received == -1) {
            //other error
            break;
        }

        switch (action) {
            case MOVE_LEFT:
                move_left(board);
                break;

            case MOVE_RIGHT:
                move_right(board);
                break;

            case ROTATE_LEFT:
                rotate_left(board);
                break;

            case ROTATE_RIGHT:
                rotate_right(board);
                break;

            case QUIT:
                //call quit
                return;
            
            case READY:
                //call ready
                break;

            default:
                break;
        }
        PlayerGameState snapshot;
        snapshot.board = *board;
        snapshot.self = *self;
        snapshot.other = *other;

        if(send_all(client_fd, &snapshot, sizeof(snapshot)) == -1){
            //error
        }
    }
}
