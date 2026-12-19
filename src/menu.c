#include <ncurses.h>

#include "../include/renderer.h"

void process_initial_menu(){

    int ch = getch();

    switch(ch){
        case '1':
            //hosting function
            break;
        case '2':
            //joining function
            break;
        case '3':
            //quit
            break;
    }
}