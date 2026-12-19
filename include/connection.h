#ifndef CONNECTION_H
#define CONNECTION_H

#include <stddef.h>

int send_all(int socket_fd, const void* data, size_t length);
int recieve_all(int socket_fd, void* buffer, size_t length);

#endif