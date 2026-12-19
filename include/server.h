#ifndef SERVER_H
#define SERVER_H

#include "client.h"
#include "constants.h"

int make_server_socket();
void* accept_client(void*);

typedef struct{

    int server_fd;
    Client clients[MAX_USERS - 2];
    int client_count;
    
}ServerState;


#endif