#include <sys/socket.h>
#include <errno.h>
#include <stddef.h>


int send_all(int socket_fd, const void* data, size_t length){

    const char* ptr = data;
    size_t total_sent = 0;

    while(total_sent < length){

        ssize_t sent = send(socket_fd, ptr + total_sent,length - total_sent, 0);
        if(sent < 0){
            if (errno == EINTR)
                continue;
            return -1;
        }
        if(sent == 0){
            return -1;
        }

        total_sent += sent;
    }
    return 1;
}

int receive_all(int socket_fd, void* buffer, size_t length){

    char *ptr = buffer;
    size_t total_received = 0;

    while(total_received < length){

        ssize_t received = recv(socket_fd, ptr + total_received, length - total_received, 0);

        if(received == 0){
            return 0;
        }

        if (received < 0) {
            if (errno == EINTR)
                continue;

            return -1; 
        }

        total_received += (size_t)received;

    }
    return 1;
}