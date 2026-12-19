#include <ncurses.h>

#include "../include/renderer.h"
#include "../include/menu.h"


MenuChoice process_initial_menu(WINDOW* window){

    render_initial_menu(window);

    while(true){

        int ch = wgetch(window);
        
        switch(ch){
            case '1':
                return MENU_HOST;
            case '2':
                return MENU_JOIN;
            case '3':
                return MENU_QUIT;
            default:
                break;
        }
    }

}