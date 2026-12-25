#include <ncurses.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#include "../include/board.h"
#include "../include/renderer.h"
#include "../include/player.h"
#include "../include/client.h"
#include "../include/connection.h"


int connect_to_server(const char* ip_addr){

    int client_fd = socket(AF_INET, SOCK_STREAM, 0);

    if (client_fd < 0) {
        return -1;
    }

    struct sockaddr_in server_addr = {0};

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);

    if (inet_pton(AF_INET, ip_addr, &server_addr.sin_addr) <= 0){
        close(client_fd);
        return -1;
    }

    if (connect(client_fd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0){
        close(client_fd);
        return -1;
    }

    return client_fd;
}

void* get_server_data(void* args){

    ClientInfo* client_info = (ClientInfo*)args;
        
    ClientState* client_state = client_info -> state;
    int client_fd = client_info -> client_owned_client_fd;

    while(1){

        GameSnapshot snapshot = {0};
        int result = receive_all(client_fd, &snapshot, sizeof(snapshot));
        if(result <= 0){
            break;
        }

        pthread_mutex_lock(&(client_state -> client_state_mutex));
        client_state -> snapshot = snapshot;
        pthread_mutex_unlock(&(client_state -> client_state_mutex));
    }
    client_state -> host_disconnected = true;
    return NULL;
}

void send_action(ActionData* data, int client_fd){

    int result = send_all(client_fd, data, sizeof(*data));
    if(result <= 0){
        //error
    }
}
