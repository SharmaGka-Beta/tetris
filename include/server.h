#ifndef SERVER_H
#define SERVER_H

#include "client.h"
#include "constants.h"
#include "game_logic.h"
#include "action_queue.h"

int make_server_socket();
void* accept_client(void*);
void* server_side_loop(void* args);

typedef struct{

    int server_fd;
    Client clients[MAX_USERS];
    int client_count;

    bool host_connected;
    bool player2_connected;

    bool host_ready;
    bool player2_ready;

    GameState game_state;

    ActionQueue action_queue;
    
}ServerState;


#endif