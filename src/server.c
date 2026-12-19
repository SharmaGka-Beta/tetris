#include <sys/socket.h>
#include <arpa/inet.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <errno.h>

#include <stdio.h>

#include "../include/client.h"
#include "../include/connection.h"
#include "../include/board.h"
#include "../include/piece.h"
#include "../include/game_logic.h"
#include "../include/player.h"
#include "../include/constants.h"
#include "../include/server.h"

int make_server_socket(){

    int server_fd = socket(AF_INET, SOCK_STREAM, 0);

    if(server_fd < 0){
        return -1;
    }
    struct sockaddr_in server_addr;

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    int opt = 1;

    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
        close(server_fd);
        return -1;
    }

    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        close(server_fd);
        return -1;
    }

    if (listen(server_fd, 5) < 0){
        close(server_fd);
        return -1;
    }

    return server_fd;
}

void* accept_client(void* args){

    ServerState* server_fd = (ServerState*)args;

    while(true){
        int client_fd = accept(server_fd, NULL, NULL);
        
        if (client_fd < 0) {
            if (errno == EINTR){
                continue;
            }
            
            break;
        }

        //do something with client
    }

    return NULL;
}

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
