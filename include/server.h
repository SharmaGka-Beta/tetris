#ifndef SERVER_H
#define SERVER_H

#include "client.h"
#include "constants.h"
#include "game_logic.h"
#include "action_queue.h"

typedef enum{

    HOST_WAITING,
    NOT_READY,
    GAME_STARTED

} ServerCondition;


typedef struct{

    int server_fd;
    Client clients[MAX_USERS];
    int client_count;
    pthread_mutex_t clients_mutex;

    bool host_connected;
    bool player2_connected;

    bool running;

    GameState game_state;

    ActionQueue action_queue;

    ServerCondition cond;

    
}ServerState;

typedef struct{

    ServerState* server_state;
    int client_id;

}ClientHandler;

int make_server_socket();
void* accept_client(void*);
void* server_side_loop(void* args);
ServerState initialize_server_state();


#endif