#ifndef MENU_H
#define MENU_H

#include <ncurses.h>

typedef enum{

    MENU_HOST,
    MENU_JOIN,
    MENU_QUIT,
    OPTION_COUNT

}MenuChoice;

MenuChoice process_initial_menu(WINDOW*, const char* error_message);

#endif