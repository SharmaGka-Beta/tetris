#include <sys/socket.h>

#include "../include/client.h"
#include "../include/connection.h"


void handle_player(int client_fd){

    Action action;

    while(1){

        ssize_t recieved = recieve_all(client_fd, &action, sizeof(action));

        if (recieved == 0) {
            //player disconnected
            break;
        }

        if (recieved == -1) {
            //other error
            break;
        }

        switch (action) {
            case MOVE_LEFT:
                //call move left
                break;

            case MOVE_RIGHT:
                //call move right
                break;

            case ROTATE_LEFT:
                //call rotate left
                break;

            case ROTATE_RIGHT:
                //call rotate right
                break;

            case QUIT:
                //call quit
                return;
            
            case READY:
                //call ready
                break;

            default:
                break;
        }
    }
}
