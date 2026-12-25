#ifndef CLIENT_H
#define CLIENT_H

#include "action_queue.h"
#include "shared_types.h"
#include "game_logic.h"


typedef enum{
    HOST_CONNECTION,
    PLAYER_CONNECTION
}ConnectionType;


typedef struct{

    GameState game_state;
    ClientRole role;
    int idx;
    ServerCondition cond;
    Result result;

} GameSnapshot;

typedef struct{
    
    GameSnapshot snapshot;
    bool host_disconnected;
    pthread_mutex_t client_state_mutex;

}ClientState;

typedef struct{

    ClientState* state;
    int client_owned_client_fd;

} ClientInfo;

int connect_to_server(const char* ip_addr);
void send_action(ActionData* data, int client_fd);
void* get_server_data(void* args);
            

#endif