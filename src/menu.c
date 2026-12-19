#include <ncurses.h>

#include "../include/renderer.h"
#include "../include/menu.h"


MenuChoice process_initial_menu(WINDOW* window){

    
    int selected = 0;
    
    while(true){
        
        render_initial_menu(window, selected);
        int ch = wgetch(window);
        
        switch(ch){

            case KEY_UP:
                selected--;
                if(selected < 0){
                    selected = OPTION_COUNT - 1;
                }
                break;

            case KEY_DOWN:
                selected++;
                if(selected >= OPTION_COUNT){
                    selected = 0;
                }
                break;

            case '\n':
            case KEY_ENTER:
                return (MenuChoice)selected;
            default:
                break;
        }
    }

}