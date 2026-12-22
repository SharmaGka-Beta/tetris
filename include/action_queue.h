#ifndef ACTION_QUEUE_H
#define ACTION_QUEUE_H

#include <pthread.h>

#include "constants.h"

typedef struct ServerState ServerState;


typedef enum{
    MOVE_LEFT,
    MOVE_RIGHT,
    ROTATE_LEFT,
    ROTATE_RIGHT,
    SOFT_DROP,
    QUIT,
    READY,
    NONE

}Action;

typedef struct{

    Action action;
    int client_idx;

}ActionData;

typedef struct{

    ActionData queue[MAX_QUEUE_SIZE];

    int front;
    int back;
    int count;

    pthread_mutex_t mutex;
    
}ActionQueue;

bool push(ServerState* state, ActionData* action);
bool pop(ServerState* state, ActionData* action);

#endif