#include "../include/action_queue.h"
#include "../include/server.h"

bool push(ServerState* state, ActionData* action){

    ActionQueue* action_queue = &(state -> action_queue);

    pthread_mutex_lock(&action_queue->mutex);

    if(action_queue -> count >= 128){
        pthread_mutex_unlock(&action_queue->mutex);
        return false;
    }

    (action_queue -> queue)[action_queue -> back] = *action;

    action_queue -> back = ((action_queue -> back)+1)%128;
    (action_queue -> count)++;

    pthread_mutex_unlock(&action_queue->mutex);
    return true;

}

bool pop(ServerState* state, ActionData* action){

    ActionQueue* action_queue = &(state -> action_queue);

    pthread_mutex_lock(&action_queue -> mutex);

    if(action_queue -> count <= 0){
        pthread_mutex_unlock(&action_queue -> mutex);
        return false;
    }
    *action = (action_queue -> queue)[action_queue -> front];

    action_queue -> front = ((action_queue -> front)+1)%128;
    (action_queue -> count)--;

    pthread_mutex_unlock(&action_queue -> mutex);
    return true;
}