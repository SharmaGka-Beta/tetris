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


long long get_time_ms() {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);

    return (long long)ts.tv_sec * 1000
         + ts.tv_nsec / 1000000;
}

int get_base_points(int lines){

    if(lines == 0){
        return 0;
    }
    if(lines == 1){
        return BASE_SCORE_1;
    }
    if(lines == 2){
        return BASE_SCORE_2;
    }
    if(lines == 3){
        return BASE_SCORE_3;
    }
    if(lines == 4){
        return BASE_SCORE_4;
    }
    return BASE_SCORE_MORE;
}

void game_loop(WINDOW* window, Board* board, WINDOW* side_window){

    int running = 1;

    long long last_fall = get_time_ms();

    long long curr_fall_time = INITIAL_FALLING_TIME;
    long long fall_time = curr_fall_time;
    bool new_piece = true;

    

    Player player;
    player.level = 1;
    player.score = 0;
    player.combo = 0;
    player.game_over = -1;

    int cleared_lines = 0;


    redraw_sidewindow(side_window, &player, 0);

    while(running){

        int ch = getch();

        if(ch == 'q'){
            running = 0;
        }
        else if(!player.game_over && ch == KEY_LEFT){
            move_left(board);
        }
        else if(!player.game_over && ch == KEY_RIGHT){
            move_right(board);
        }
        else if(!player.game_over && ch == 'a'){
            rotate_left(board);
        }
        else if(!player.game_over && ch == 'd'){
            rotate_right(board);
        }
        else if(player.game_over && ch == 'r'){
            memset(board, 0, sizeof(*board));

            curr_fall_time = INITIAL_FALLING_TIME;
            fall_time = curr_fall_time;
            last_fall = get_time_ms();

            new_piece = true;

            player.level = 1;
            cleared_lines = 0;
            player.score = 0;
            player.combo = 0;
            player.game_over = 0;

            redraw_sidewindow(side_window, &player, 0);
        }
        else if(ch == 's'){
            player.game_over = 0;
            redraw_sidewindow(side_window, &player, 0);
        }

        if (!player.game_over && ch == KEY_DOWN) {
            fall_time = FAST_FALLING_TIME;
        } 
        else{
            fall_time = curr_fall_time;
        }

        long long current_time = get_time_ms();

        if (!player.game_over && current_time - last_fall >= fall_time){

            if(new_piece){
                if(!spawn_block(board)){
                    player.game_over = 1;
                    redraw_sidewindow(side_window, &player, 0);

                }
                else{
                    new_piece = false;
                }
            }
            else if(!can_fall(board)){
                int deleted_rows = convert_piece(window, board);
                if(deleted_rows > 0){

                    cleared_lines += deleted_rows;
                    while(cleared_lines >= LINES_FOR_LEVEL_UP){
                        player.level++;
                        if(player.level%LEVELS_PER_SPEEDUP == 0 && curr_fall_time > 100){
                            curr_fall_time *= FALL_TIME_REDUCTION_FACTOR;
                        }
                        cleared_lines -= 10;
                    }

                    player.score += get_base_points(deleted_rows)*(player.level);
                    player.score += player.combo*(player.level)*COMBO_POINTS_SCALING_FACTOR;
                    player.combo += 1;
                }
                else{
                    player.combo = 0;
                }
                redraw_sidewindow(side_window, &player, 0);
                new_piece = true;
            }
            else{
                fall(window, board);
            }

            last_fall = current_time;
        }

        redraw_window(window, board);
    }
}

//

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

// void run_game(ServerState* server, WINDOW* main_window, WINDOW* side_window_self, WINDOW* side_window_other){

//     while(1){

//         if(server->host_connected && !server->player2_connected){
            
//         }
//         else if(server->host_connected && server->player2_connected){
//             for(int i = 0; i < server->client_count; i++){
//                 //send game to every client based on their role
//             }
//         }
//     }
// }

int main(){
    
    initialize();

    int total_rows, total_cols;
    getmaxyx(stdscr, total_rows, total_cols);

    Dimensions dim = get_window_dimensions(total_rows, total_cols);

    WINDOW* menu_window = newwin(dim.board_rows_count, dim.board_cols_count, dim.board_rows_start, dim.board_cols_start);
    keypad(menu_window, TRUE);

    MenuChoice menu_choice = process_initial_menu(menu_window);

    pthread_t client_listener_thread, server_thread, client_thread;

    ServerState server_state = {0};
    pthread_mutex_init(&server_state.action_queue.mutex, NULL);

    int client_owned_client_fd = -1;
    ClientRole assigned_role = -1;

    if(menu_choice == MENU_QUIT){
        delwin(menu_window);
        endwin();
        return 0;
    }


    else if(menu_choice == MENU_HOST){
        int server_fd = make_server_socket();

        if(server_fd < 0){
            //error
        }

        server_state.server_fd = server_fd;

        int listener_thread_result = pthread_create(&client_listener_thread, NULL, accept_client, &server_state);

        if(listener_thread_result != 0){
            //error
        }

        client_owned_client_fd = connect_to_server(SELF_IP);
        if(client_owned_client_fd == -1){
            //error
        }
        ConnectionType connection = HOST_CONNECTION;

        int connection_result = send_all(client_owned_client_fd, &connection, sizeof(connection));

        if(connection_result != 1){
            //error
        }
        int handshake_result = receive_all(client_owned_client_fd, &assigned_role, sizeof(assigned_role));
        if(handshake_result <= 0){
            //error
        }

        int server_thread_result = pthread_create(&server_thread, NULL, server_side_loop, &server_state);

        if(server_thread_result != 0){
            //error
        }

        //create client thread for host

    }
    else if(menu_choice == MENU_JOIN){
        char ip_addr[INET_ADDRSTRLEN];

        take_input(menu_window, ip_addr, INET_ADDRSTRLEN - 1);

        client_owned_client_fd = connect_to_server(ip_addr);

        if(client_owned_client_fd == -1){
            //error
        }
        ConnectionType connection = PLAYER_CONNECTION;

        int connection_result = send_all(client_owned_client_fd, &connection, sizeof(connection));

        if(connection_result != 1){
            //error
        }
        int handshake_result = receive_all(client_owned_client_fd, &assigned_role, sizeof(assigned_role));
        if(handshake_result <= 0){
            //error
        }

        //create client thread
    }

    WINDOW* side_window_self = newwin(dim.board_rows_count, dim.board_cols_count, dim.board_rows_start, dim.board_cols_start - dim.board_cols_count);
    WINDOW* side_window_other = newwin(dim.board_rows_count, dim.board_cols_count, dim.board_rows_start, dim.board_cols_start + dim.board_cols_count);
    
    //game loop

    if(menu_choice == MENU_HOST){
        pthread_join(client_listener_thread, NULL);
        pthread_join(server_thread, NULL);
        close(server_state.server_fd);
    }
    

    close(client_owned_client_fd);

    delwin(menu_window);
    delwin(side_window_self);
    delwin(side_window_other);
    endwin();
    return 0;
}

