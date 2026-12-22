#ifndef CLIENT_H
#define CLIENT_H

#include <ncurses.h>
#include "board.h"
#include "player.h"
#include "action_queue.h"
#include "server.h"


typedef enum{
    HOST,
    PLAYER2,
    SPECTATOR
}ClientRole;

typedef enum{
    HOST_CONNECTION,
    PLAYER_CONNECTION
}ConnectionType;


typedef struct{
    int client_fd;
    ClientRole role;
}Client;

typedef struct{

    GameState game_state;
    ClientRole role;
    ServerCondition cond;

} GameSnapshot;

typedef struct{
    
    GameSnapshot snapshot;
    pthread_mutex_t client_state_mutex;

}ClientState;

typedef struct{

    ClientState* state;
    int client_owned_client_fd;

} ClientInfo;

void update_player(WINDOW* window, int server_fd, WINDOW* side_window_own, WINDOW* side_window_other);
int connect_to_server(const char* ip_addr);
void send_action(ActionData* data, int client_fd);
void* get_server_data(void* args);
            

#endif