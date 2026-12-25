#include <ncurses.h>
#include <time.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>
#include <stdio.h>
#include <arpa/inet.h>

#include "include/board.h"
#include "include/piece.h"
#include "include/game_logic.h"
#include "include/renderer.h"
#include "include/player.h"
#include "include/menu.h"
#include "include/server.h"
#include "include/client.h"
#include "include/connection.h"

void make_windows(Windows* windows, ClientRole assigned_role, Dimensions* dim){

    if(assigned_role == HOST || assigned_role == PLAYER2){
        windows->board_self = newwin(dim->board_rows_count, dim->board_cols_count, dim->board_rows_start, dim->board_cols_start);
        windows->board_other = NULL;
        windows->side_window_self = newwin(dim->board_rows_count, dim->board_cols_count, dim->board_rows_start, dim->board_cols_start - dim->board_cols_count);
        windows->side_window_other = newwin(dim->board_rows_count, dim->board_cols_count, dim->board_rows_start, dim->board_cols_start + dim->board_cols_count);
    }
    else{
        int midway = getmaxx(stdscr)/2;
        windows->board_self = newwin(dim->board_rows_count, dim->board_cols_count, dim->board_rows_start, midway - dim->board_cols_count);
        windows->board_other = newwin(dim->board_rows_count, dim->board_cols_count, dim->board_rows_start, midway);
        windows->side_window_self = newwin(dim->board_rows_count, dim->board_cols_count, dim->board_rows_start, midway - 2*dim->board_cols_count);
        windows->side_window_other = newwin(dim->board_rows_count, dim->board_cols_count, dim->board_rows_start, midway + dim->board_cols_count);
    }
}

void print_role(ClientRole assigned_role){

    if(assigned_role == HOST){
        mvwprintw_centered(stdscr, getmaxy(stdscr)-3, "You are the Host");
        char ip_addr[INET_ADDRSTRLEN];
        get_local_ip(ip_addr);
        mvwprintw_centered(stdscr, getmaxy(stdscr)-2, "You are on %s", ip_addr);
    }
    else if(assigned_role == PLAYER2){
        mvwprintw_centered(stdscr, getmaxy(stdscr)-3, "You are Player 2");
    }
    else if(assigned_role == SPECTATOR){
        mvwprintw_centered(stdscr, getmaxy(stdscr)-3, "You are a Spectator");
    }
}


void game_loop(ClientState* client_state, int client_owned_client_fd, Windows* windows, Dimensions* dim){

    timeout(50);

    ClientRole layout_role = -1;

    while(1){

        //render ui here
        int ch = getch();

        pthread_mutex_lock(&client_state->client_state_mutex);
        GameSnapshot snapshot = client_state -> snapshot;
        bool host_disconnected = client_state -> host_disconnected;
        pthread_mutex_unlock(&client_state->client_state_mutex);

        ClientRole assigned_role = snapshot.role;
        int idx = snapshot.idx;

        if(ch == 'q'){
            break;
        }

        if(layout_role != assigned_role){

            if(windows->board_self) delwin(windows->board_self);
            if(windows->board_other) delwin(windows->board_other);
            if(windows->side_window_self) delwin(windows->side_window_self);
            if(windows->side_window_other) delwin(windows->side_window_other);
            *windows = (Windows){0};

            clear();
            wattron(stdscr, A_BOLD);
            print_role(assigned_role);
            wattroff(stdscr, A_BOLD);
            refresh();

            make_windows(windows, assigned_role, dim);
            layout_role = assigned_role;
        }

        if(host_disconnected){
            wattron(stdscr, A_BOLD);
            mvwprintw_centered(stdscr, getmaxy(stdscr)-2, "The host has disconnected. Press q to exit.");
            wattroff(stdscr, A_BOLD);
            refresh();
            continue;
        }

        if(snapshot.cond == HOST_WAITING){
            hosting_window(windows->board_self, windows->side_window_self, windows->side_window_other, &snapshot);
            continue;
        }
        
        render_game(windows->board_self, windows->board_other, windows->side_window_self, windows->side_window_other, &snapshot);

        if(snapshot.cond == NOT_READY && snapshot.result != NO_RESULT){
            const char* result = "It's a draw!";
            if(snapshot.result == HOST_WON){
                result = "The host wins!";
            }
            else if(snapshot.result == PLAYER2_WON){
                result = "The challenger wins!";
            }
            wattron(stdscr, A_BOLD);
            mvwprintw_centered(stdscr, 2, result);
            wattroff(stdscr, A_BOLD);

        }
        refresh();

        if(assigned_role == SPECTATOR){
            continue;
        }

        ActionData action = {0};
        action.client_idx = idx;
        bool valid_action = true;
        bool premature_send = false;

        bool started = snapshot.cond == GAME_STARTED;

        if(ch == 'r'){
            action.action = READY;
            premature_send = true;
        }

        if(!started){
            if(premature_send){
                send_action(&action, client_owned_client_fd);
            }
            continue;
        }
        if(ch == KEY_LEFT){
            action.action = MOVE_LEFT;
        }
        else if(ch == KEY_RIGHT){
            action.action = MOVE_RIGHT;
        }
        else if(ch == 'a'){
            action.action = ROTATE_LEFT;
        }
        else if(ch == 'd'){
            action.action = ROTATE_RIGHT;
        }
        else if(ch == KEY_DOWN){
            action.action = SOFT_DROP;
        }
        else{
            valid_action = false;
        }

        if(assigned_role != SPECTATOR && valid_action){
            send_action(&action, client_owned_client_fd);
        }

    }
}

void initialize_colors(){
    init_pair(1, COLOR_MAGENTA, COLOR_MAGENTA);
    init_pair(2, COLOR_CYAN, COLOR_CYAN);
    init_pair(3, COLOR_YELLOW, COLOR_YELLOW);
    init_pair(4, COLOR_BLUE, COLOR_BLUE);
    init_pair(5, COLOR_RED, COLOR_RED);
    init_pair(6, COLOR_GREEN, COLOR_GREEN);
    init_pair(7, COLOR_WHITE, COLOR_WHITE);
}

void initialize(){

    srand(time(NULL));

    initscr();
    cbreak();
    noecho();
    curs_set(0);
    keypad(stdscr, TRUE);
    nodelay(stdscr, TRUE);

    start_color();
    use_default_colors();

    initialize_colors();
}

int main(){
    
    initialize();

    int total_rows, total_cols;
    getmaxyx(stdscr, total_rows, total_cols);

    Dimensions dim = get_window_dimensions(total_rows, total_cols);

    WINDOW* menu_window = newwin(dim.board_rows_count, dim.board_cols_count, dim.board_rows_start, dim.board_cols_start);
    keypad(menu_window, TRUE);

    pthread_t client_listener_thread, server_thread, client_thread;

    ServerState server_state = {0};

    int client_owned_client_fd = -1;
    ClientRole assigned_role = -1;

    ClientState client_state = {0};
    pthread_mutex_init(&(client_state.client_state_mutex), NULL);

    const char* error_message = NULL;
    MenuChoice menu_choice;

    ClientInfo info = {0};

    while(true){

        menu_choice = process_initial_menu(menu_window, error_message);

        if(menu_choice == MENU_QUIT){
            delwin(menu_window);
            endwin();
            return 0;
        }


        else if(menu_choice == MENU_HOST){
            int server_fd = make_server_socket();

            if(server_fd < 0){
                error_message = "Could not make server";
                continue;
            }

            initialize_server_state(&server_state);
            server_state.server_fd = server_fd;

            int listener_thread_result = pthread_create(&client_listener_thread, NULL, accept_client, &server_state);

            if(listener_thread_result != 0){
                error_message = "Could not make server";
                close(server_fd);
                continue;
            }

            client_owned_client_fd = connect_to_server(SELF_IP);
            if(client_owned_client_fd == -1){
                error_message = "Could not connect to server";
                close(server_fd);
                continue;
            }
            ConnectionType connection = HOST_CONNECTION;

            int connection_result = send_all(client_owned_client_fd, &connection, sizeof(connection));

            if(connection_result != 1){
                error_message = "Could not connect to server";
                close(server_fd);
                continue;
            }
            int handshake_result = receive_all(client_owned_client_fd, &assigned_role, sizeof(assigned_role));
            if(handshake_result <= 0){
                error_message = "Could not connect to server";
                close(server_fd);
                continue;
            }

            unsigned int seed = (unsigned int)rand();
            initialize_player(&server_state.game_state, assigned_role, seed);
            initialize_player(&server_state.game_state, PLAYER2, seed);

            int server_thread_result = pthread_create(&server_thread, NULL, server_side_loop, &server_state);

            if(server_thread_result != 0){
                error_message = "Could not start server";
                close(server_fd);
                continue;
            }
            client_state.snapshot.cond = HOST_WAITING;

            info.state = &client_state;
            info.client_owned_client_fd = client_owned_client_fd;

            client_state.snapshot.role = assigned_role;

            int client_thread_result = pthread_create(&client_thread, NULL, get_server_data, &info);

            if(client_thread_result != 0){
                error_message = "Could not connect to server";
                close(server_fd);
                continue;
            }
            break;

        }
        else if(menu_choice == MENU_JOIN){
            char ip_addr[INET_ADDRSTRLEN];

            take_input(menu_window, ip_addr, INET_ADDRSTRLEN - 1);

            client_owned_client_fd = connect_to_server(ip_addr);

            if(client_owned_client_fd == -1){
                error_message = "Could not connect to server";
                continue;
            }
            ConnectionType connection = PLAYER_CONNECTION;

            int connection_result = send_all(client_owned_client_fd, &connection, sizeof(connection));

            if(connection_result != 1){
                error_message = "Could not connect to server";
                continue;
            }
            int handshake_result = receive_all(client_owned_client_fd, &assigned_role, sizeof(assigned_role));
            if(handshake_result <= 0){
                error_message = "Could not connect to server";
                continue;
            }


            client_state.snapshot.cond = NOT_READY;

            info.state = &client_state;
            info.client_owned_client_fd = client_owned_client_fd;

            client_state.snapshot.role = assigned_role;

            int client_thread_result = pthread_create(&client_thread, NULL, get_server_data, &info);

            if(client_thread_result != 0){
                error_message = "Could not connect to server";
                continue;
            }
            break;

        }
    }


    delwin(menu_window);

    Windows windows = {0};

    game_loop(&client_state, client_owned_client_fd, &windows, &dim);

    shutdown(client_owned_client_fd, SHUT_RDWR);
    pthread_join(client_thread, NULL);
    close(client_owned_client_fd);

    if(menu_choice == MENU_HOST){
        pthread_join(client_listener_thread, NULL);
        pthread_join(server_thread, NULL);
        close(server_state.server_fd);
    }
    

    endwin();
    return 0;
}

