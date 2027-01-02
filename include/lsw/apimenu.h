#ifndef LSW_APIMENU_H
#define LSW_APIMENU_H

#include "lsw/menutypes.h"

// what a kind of menu does. The name is that of the Mac demo
typedef struct {
    int id; // guess: the name
    void (*enter)(MENU *menu); // guess: the names of these four
    void (*draw)(MENU *menu);
    void (*update)();
    void (*leave)(MENU *menu);
    short x; // where the cursor was, or -1
    short y;
    signed char wraps; // 1: the cursor goes from the last line to the first
} MENUFNINFO_s;

typedef void MENUSLOTSFN(MENU *menu, float y);

// The menus of the memory card, by the functions that MenuInfo has for them. guess: the names
enum {
    MENU_SAVE = 0x3E8,
    MENU_DONT_REMOVE_CARD,
    MENU_INSERT_CARD,
    MENU_NO_SPACE,
    MENU_NO_CARD,
    MENU_NO_DATA,
    MENU_FORMAT_CONFIRM,
    MENU_FORMATTING,
    MENU_SAVE_CONFIRM,
    MENU_SAVING,
    MENU_AUTOSAVE_WARNING,
    MENU_AUTOSAVE_CANCEL,
    MENU_LOAD,
    MENU_LOAD_CONFIRM,
    MENU_LOADING,
    MENU_NO_SAVE_CONFIRM,
};

#define MENU_LANGUAGES 9
#define MENU_LEVELS 10 // guess: the name: menus that are open over one another

#endif
