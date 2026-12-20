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
#include "../include/action_queue.h"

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

    ServerState* server_state = (ServerState*)args;

    int server_fd = server_state -> server_fd;

    while(true){
        
        int client_fd = accept(server_fd, NULL, NULL);

        if(server_state -> client_count >= MAX_USERS){
            close(client_fd);
            continue;
        }

        
        if (client_fd < 0) {
            if (errno == EINTR){
                continue;
            }
            
            break;
        }

        ConnectionType connection;
        int result = receive_all(client_fd, &connection, sizeof(connection));

        if(result <= 0){
            close(client_fd);
            continue;
        }

        Client client;
        client.client_fd = client_fd;

        switch (connection){

            case HOST_CONNECTION:

                if(server_state -> host_connected){
                    close(client_fd);
                    continue;
                }
                client.role = HOST;
                send_all(client_fd, HOST, sizeof(client.role));
                server_state -> host_connected = true;
                initialize_player(&(server_state -> game_state), 0);
                break;
            
            case PLAYER_CONNECTION:
                if(server_state -> player2_connected){
                    client.role = SPECTATOR;
                    send_all(client_fd, SPECTATOR, sizeof(client.role));
                }
                else{
                    client.role = PLAYER2;
                    send_all(client_fd, PLAYER2, sizeof(client.role));
                    server_state -> player2_connected = true;
                    initialize_player(&(server_state -> game_state), 1);
                }
                break;

            default:
                close(client_fd);
                continue;

        }

        (server_state -> clients)[server_state -> client_count] = client; 
        (server_state -> client_count)++;
    }

    return NULL;
}

PlayerGameState create_player_snapshot(ServerState* server_state, ClientRole role){

    PlayerGameState snapshot;

    int other_index = (role == HOST) ? PLAYER2 : HOST;

    snapshot.board = (server_state -> game_state).boards[role];
    snapshot.self = (server_state -> game_state).players[role];
    snapshot.other = (server_state -> game_state).players[other_index];

    return snapshot;
}

void* server_side_loop(void* args){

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
