#include <sys/socket.h>
#include <arpa/inet.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <errno.h>
#include <time.h>
#include <stdlib.h>
#include <ifaddrs.h>
#include <netinet/in.h>
#include <net/if.h>

#include "../include/client.h"
#include "../include/connection.h"
#include "../include/board.h"
#include "../include/piece.h"
#include "../include/game_logic.h"
#include "../include/player.h"
#include "../include/constants.h"
#include "../include/server.h"
#include "../include/action_queue.h"


int get_local_ip(char* ip_buffer){

    struct ifaddrs *interfaces, *ifa;

    if (getifaddrs(&interfaces) == -1){
        return -1;
    }

    for (ifa = interfaces; ifa != NULL; ifa = ifa->ifa_next){

        if (ifa->ifa_addr == NULL){
            continue;
        }

        if (strcmp(ifa->ifa_name, "wlo1") == 0 && ifa->ifa_addr->sa_family == AF_INET){

            struct sockaddr_in* addr = (struct sockaddr_in*)ifa->ifa_addr;

            if (inet_ntop(AF_INET, &addr->sin_addr, ip_buffer, INET_ADDRSTRLEN) == NULL){
                freeifaddrs(interfaces);
                return -1;
            }

            freeifaddrs(interfaces);
            return 0;
        }
    }

    freeifaddrs(interfaces);
    return -1;
}

void initialize_server_state(ServerState* server_state){

    memset(server_state, 0, sizeof(*server_state));
    pthread_mutex_init(&server_state -> action_queue.mutex, NULL);
    pthread_mutex_init(&server_state -> clients_mutex, NULL);
    server_state -> running = true;

}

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

        if (client_fd < 0) {
            if (errno == EINTR)
                continue;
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
        
        ClientRole role;
        pthread_mutex_lock(&server_state->clients_mutex);

        if(server_state->client_count >= MAX_USERS){
            close(client_fd);
            pthread_mutex_unlock(&server_state->clients_mutex);
            continue;
        }

        switch (connection){

            case HOST_CONNECTION:

                if(server_state->host_connected){
                    close(client_fd);
                    pthread_mutex_unlock(&server_state->clients_mutex);
                    continue;
                }
                role = HOST;
                client.role = role;
                server_state -> host_connected = true;
                break;
            
            case PLAYER_CONNECTION:
                if(server_state->player2_connected){
                    role = SPECTATOR;
                    client.role = role;
                }
                else{
                    role = PLAYER2;
                    client.role = role;
                    server_state -> player2_connected = true;
                    server_state -> cond = NOT_READY;
                }
                break;

            default:
                close(client_fd);
                pthread_mutex_unlock(&server_state->clients_mutex);
                continue; 

        }

        pthread_mutex_unlock(&server_state->clients_mutex);

        result = send_all(client_fd, &role, sizeof(role));
        if(result <= 0){
            //error 
        }

        pthread_mutex_lock(&server_state->clients_mutex);
        (server_state -> clients)[server_state -> client_count] = client; 
        (server_state -> client_count)++;
        pthread_mutex_unlock(&server_state->clients_mutex);
        


        pthread_t client_handler_thread;

        ClientHandler* client_handler = malloc(sizeof(ClientHandler));
        client_handler -> server_state = server_state;
        client_handler -> client_fd = client_fd;
        client_handler -> role = role;

        int handler_thread_result = pthread_create(&client_handler_thread, NULL, handle_client, client_handler);

        if(handler_thread_result != 0){
            free(client_handler);
            //error
        }
        pthread_detach(client_handler_thread);
    }

    return NULL;
}

GameSnapshot create_player_snapshot(ServerState* server_state, ClientRole role, int idx){

    GameSnapshot snapshot = {0};

    int self_idx = role;
    int other_index = (role == PLAYER2) ? HOST : PLAYER2;

    if(role == SPECTATOR){
        self_idx = 0;
    }

    snapshot.game_state.boards[0] = (server_state -> game_state).boards[self_idx];
    snapshot.game_state.boards[1] = (server_state -> game_state).boards[other_index];
    snapshot.game_state.players[0] = (server_state -> game_state).players[self_idx];
    snapshot.game_state.players[1] = (server_state -> game_state).players[other_index];
    snapshot.role = role;
    snapshot.cond = server_state->cond;
    snapshot.idx = idx;
    snapshot.result = server_state->result;


    return snapshot;
}

long long get_time_ms() {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);

    return (long long)ts.tv_sec * 1000
         + ts.tv_nsec / 1000000;
}

void* server_side_loop(void* args){

    ServerState* server_state = (ServerState*)args;
    
    while(true){

        pthread_mutex_lock(&server_state->clients_mutex);
        if(!server_state->running){
            pthread_mutex_unlock(&server_state->clients_mutex);
            break;
        }

        bool player2_connected = server_state->player2_connected;

        int processed = 0;
        ActionData data;
        while(processed < 10){
            bool result = pop(server_state, &data);
            if(!result){
                break;
            }

            handle_player_action(server_state, &data);
            processed++;
        }

        Client clients[MAX_USERS];
        GameSnapshot snapshots[MAX_USERS];

        if(!player2_connected){

            GameSnapshot snapshot = {0};

            int client_count = server_state -> client_count;

            
            for(int i = 0; i < client_count; i++){
                
                int client_fd = (server_state->clients)[i].client_fd;
                clients[i] = server_state->clients[i];
                snapshots[i] = snapshot;
            }

            pthread_mutex_unlock(&server_state->clients_mutex);

            for(int i = 0; i < client_count; i++){
                int result = send_all(clients[i].client_fd, &snapshots[i], sizeof(snapshots[i]));
                
                if(result == -1){
                    //error
                }
            }

            usleep(10000); //10ms
            continue;
        }

        if(server_state->game_state.players[0].game_over && server_state->game_state.players[1].game_over){
            if(server_state->game_state.players[0].score > server_state->game_state.players[1].score){
                server_state->result = HOST_WON;
            }
            else if(server_state->game_state.players[0].score < server_state->game_state.players[1].score){
                server_state->result = PLAYER2_WON;
            }
            else{
                server_state->result = DRAW;
            }
            reset_game(server_state);
            server_state->cond = NOT_READY;
            
        }

        bool started = server_state -> game_state.game_started;
        if(!started){

            GameSnapshot snapshot = {0};
            snapshot.cond = NOT_READY;

            int client_count = server_state -> client_count;
            snapshot.game_state.players[0].level = 1;
            snapshot.game_state.players[1].level = 1;
            snapshot.result = server_state->result;

            for(int i = 0; i < client_count; i++){

                int client_fd = (server_state->clients)[i].client_fd;
                snapshot.role = server_state->clients[i].role;

                ClientRole role = server_state->clients[i].role;
                int self_idx = role;
                int other_index = (role == PLAYER2) ? HOST : PLAYER2;

                if(role == SPECTATOR){
                    self_idx = 0;
                }
                snapshot.game_state.players[0].ready = server_state->game_state.players[self_idx].ready;
                snapshot.game_state.players[1].ready = server_state->game_state.players[other_index].ready;   
                snapshot.idx = i;

                clients[i] = server_state->clients[i];
                snapshots[i] = snapshot;

            }
            pthread_mutex_unlock(&server_state->clients_mutex);

            for(int i = 0; i < client_count; i++){
                int result = send_all(clients[i].client_fd, &snapshots[i], sizeof(snapshots[i]));
                
                if(result == -1){
                    //error
                }
            }
            usleep(10000); //10ms
            continue;
        }


        for(int i = 0; i < 2; i++){

            long long current_time = get_time_ms();


            Player* player = &(server_state -> game_state).players[i];
            Board* board = &(server_state -> game_state).boards[i];

            if((server_state -> game_state).game_started && !player -> game_over && current_time - player -> last_fall >= player -> falling_time){
                process_board(player, board);
                player -> last_fall = player->new_piece ? 0 : current_time;
            }

        }

        int client_count = server_state -> client_count;

        for(int i = 0; i < client_count; i++){

            ClientRole role = (server_state->clients)[i].role;
            int client_fd = (server_state->clients)[i].client_fd;

            GameSnapshot snapshot = create_player_snapshot(server_state, role, i);

            clients[i] = server_state->clients[i];
            snapshots[i] = snapshot;

        }
        pthread_mutex_unlock(&server_state->clients_mutex);

        for(int i = 0; i < client_count; i++){
            int result = send_all(clients[i].client_fd, &snapshots[i], sizeof(snapshots[i]));
            
            if(result == -1){
                //error
            }
        }

        usleep(10000); //10ms

    }
    return NULL;
}

ClientRole get_role(ServerState* server_state, int client_fd){

    ClientRole role = SPECTATOR;
    pthread_mutex_lock(&server_state->clients_mutex);

    for(int i = 0; i < server_state->client_count; i++){
        if(server_state->clients[i].client_fd == client_fd){
            role = server_state->clients[i].role;
        }
    }
    pthread_mutex_unlock(&server_state->clients_mutex);
    return role;
}

void* handle_client(void* args){
    
    ClientHandler* handler = (ClientHandler*)args;
    ServerState* server_state = handler -> server_state;
    int client_fd = handler -> client_fd;
    int role = handler -> role;

    free(handler);

    while(true){
        ActionData action;

        pthread_mutex_lock(&server_state->clients_mutex);
        int running = server_state->running;
        pthread_mutex_unlock(&server_state->clients_mutex);

        if(!running){
            break;
        }

        int result = receive_all(client_fd, &action, sizeof(action));
        if(result <= 0){
            break;
        }

        role = get_role(server_state, client_fd);
        if(role == SPECTATOR){
            continue;
        }
        action.client_idx = role;
        if(!push(server_state, &action)){
            //error
        }
    }
    role = get_role(server_state, client_fd);
    player_quit(server_state, role, client_fd);
    return NULL;
}

void handle_player_action(ServerState* server_state, ActionData* data){

    Action action = data -> action;
    int idx = data -> client_idx;
    int other = (idx == 0) ? 1 : 0;

    Board* board = &(server_state -> game_state).boards[idx];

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

        case SOFT_DROP:
            Player* player = &server_state->game_state.players[idx];

            if(!player->game_over && !player->new_piece && can_fall(board)){
                fall(board);
                player->last_fall = get_time_ms();   
            }
            break;
        
        case READY:

            if(server_state->cond == GAME_STARTED || server_state->cond == HOST_WAITING){
                return;
            }
            server_state->game_state.players[idx].ready = !server_state->game_state.players[idx].ready;
            if(server_state->game_state.players[other].ready && server_state->game_state.players[idx].ready){
                server_state->cond = GAME_STARTED;
                server_state->game_state.game_started = true;
            }
            break;

        default:
            break;
    }
}

bool remove_from_clients(Client clients[MAX_USERS], int client_fd, int sz){

    int idx = -1;
    for(int i = 0; i < sz; i++){
        if(clients[i].client_fd == client_fd){
            idx = i;
            break;
        }
    }

    if(idx == -1){
        return false;
    }

    for(int i = idx; i < sz-1; i++){
        clients[i] = clients[i+1];
    }
    clients[sz-1] = (Client){0};
    return true;
}

void reset_game(ServerState* server_state){

    unsigned int seed = (unsigned int)rand();
    initialize_player(&server_state->game_state, HOST, seed);
    initialize_player(&server_state->game_state, PLAYER2, seed);

    ActionData temp;
    while(pop(server_state, &temp)){

    }

}


void player_quit(ServerState* server_state, ClientRole role, int client_fd){

    if(role == SPECTATOR){
        pthread_mutex_lock(&server_state->clients_mutex);
        if(remove_from_clients(server_state->clients, client_fd, server_state->client_count)){
            server_state->client_count--;
        }
        pthread_mutex_unlock(&server_state->clients_mutex);
    }

    else if(role == PLAYER2){
        pthread_mutex_lock(&server_state->clients_mutex);
        if(remove_from_clients(server_state->clients, client_fd, server_state->client_count)){
            server_state->client_count--;
        }
        server_state -> result = NO_RESULT;
        if(server_state->client_count < 2){
            server_state->cond = HOST_WAITING;
            server_state->game_state.game_started = false;
            server_state->player2_connected = false;
            reset_game(server_state);
        }
        else if(server_state->client_count >= 2){
            //promote spectator to player
            server_state->cond = NOT_READY;
            server_state->game_state.game_started = false;
            server_state->clients[1].role = PLAYER2;
            reset_game(server_state);
        }
        pthread_mutex_unlock(&server_state->clients_mutex);
    }
    else if(role == HOST){
        pthread_mutex_lock(&server_state->clients_mutex);
        server_state->running = false;
        shutdown(server_state->server_fd, SHUT_RDWR);

        for(int i = 0; i < server_state->client_count; i++){
            if(server_state->clients[i].client_fd != client_fd){
                shutdown(server_state->clients[i].client_fd, SHUT_RDWR);
            }
        }

        pthread_mutex_unlock(&server_state->clients_mutex);
    }
    close(client_fd);
}