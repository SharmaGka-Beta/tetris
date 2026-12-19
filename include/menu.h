#ifndef MENU_H
#define MENU_H

typedef enum{

    MENU_HOST,
    MENU_JOIN,
    MENU_QUIT

}MenuChoice;

MenuChoice process_initial_menu();

#endif