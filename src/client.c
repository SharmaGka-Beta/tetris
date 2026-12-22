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

    while(1){
        ClientInfo* client_info = (ClientInfo*)args;
        
        ClientState* client_state = client_info -> state;
        int client_fd = client_info -> client_owned_client_fd;

        GameSnapshot snapshot = {0};
        int result = recieve_all(client_fd, &snapshot, sizeof(snapshot));
        if(result <= 0){
            //error
        }

        pthread_mutex_lock(&(client_state -> client_state_mutex));
        client_state -> snapshot = *snapshot;
        pthread_mutex_unlock(&(client_state -> client_state_mutex));
    }
    return NULL;
}

void send_action(ActionData* data, int client_fd){

    int result = send_all(client_fd, data, sizeof(*data));
    if(result <= 0){
        //error
    }
}

void update_player(WINDOW* window, int server_fd, WINDOW* side_window_own, WINDOW* side_window_other){

    PlayerGameState state;

    int received = receive_all(server_fd, &state, sizeof(state));

    if (received != 1) {
        //error
        return;
    }

    const Board* board_state = &state.board;
    const Player* self = &state.self;
    const Player* other = &state.other;

    redraw_window(window, board_state);
    redraw_sidewindow(side_window_own, self, 0);
    redraw_sidewindow(side_window_other, other, 1);

    int ch = getch();

    Action action;

    switch(ch){

        case 'q':
            action = QUIT;
            break; //
        case 'r':
            action = READY;
            break;
        case 'a':
            action = ROTATE_LEFT;
            break;
        case 'd':
            action = ROTATE_RIGHT;
            break;
        case KEY_LEFT:
            action = MOVE_LEFT;
            break;
        case KEY_RIGHT:
            action = MOVE_RIGHT;
            break;
        default:
            return;
    }
    send_all(server_fd, &action, sizeof(action));

    if (send_all(server_fd, &action, sizeof(action)) == -1) {
        // error
        return;
    }

}
