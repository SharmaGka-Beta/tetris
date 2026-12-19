#include "../include/renderer.h"
#include "../include/menu.h"


MenuChoice process_initial_menu(){

    int ch = getch();

    MenuChoice choice;

    switch(ch){
        case '1':
            choice = MENU_HOST;
            break;
        case '2':
            choice = MENU_JOIN;
            break;
        case '3':
            choice = MENU_QUIT;
            break;
    }

    return choice;
}