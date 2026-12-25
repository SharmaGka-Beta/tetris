#ifndef SERVER_H
#define SERVER_H

#include "constants.h"
#include "game_logic.h"
#include "action_queue.h"
#include "shared_types.h"
#include "client.h"


typedef struct ServerState{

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

    Result result;

    
} ServerState;

typedef struct{

    ServerState* server_state;
    int client_fd;
    ClientRole role;

}ClientHandler;

int make_server_socket();
void* accept_client(void*);
void* server_side_loop(void* args);
void initialize_server_state(ServerState*);
void* handle_client(void* args);
void handle_player_action(ServerState* server_state, ActionData* data);
int get_local_ip(char* ip_buffer);
void player_quit(ServerState* server_state, ClientRole role, int client_fd);
void reset_game(ServerState* server_state);


#endif