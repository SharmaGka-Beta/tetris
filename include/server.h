#ifndef SERVER_H
#define SERVER_H

int make_server_socket();
void* accept_client(void*);

#endif