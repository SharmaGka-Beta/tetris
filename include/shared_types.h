#ifndef SHARED_TYPES_H
#define SHARED_TYPES_H

typedef enum{
    HOST,
    PLAYER2,
    SPECTATOR
}ClientRole;


typedef struct{
    int client_fd;
    ClientRole role;
}Client;

typedef enum{

    HOST_WAITING,
    NOT_READY,
    GAME_STARTED

} ServerCondition;

#endif