#ifndef LSW_SHOP_H
#define LSW_SHOP_H

#include "lsw/nugscntypes.h"

typedef struct shopitem_s shopitem_s;

// kind of a shopitem_s. guess: the names
enum {
    SHOPITEM_CHARACTER = 0,
    SHOPITEM_HINT,
    SHOPITEM_CODE,
    SHOPITEM_EXTRA
};

// picked: the places in TopShelf; -1 for none. guess: the names
enum {
    SHELF_HINTS = 0,
    SHELF_CHARACTERS,
    SHELF_EXTRAS,
    SHELF_CODES
};

// moveitems: where the cursor goes, the things go the other way. guess: the names
enum {
    SHELF_MOVE_NONE = 0,
    SHELF_MOVE_LEFT,
    SHELF_MOVE_RIGHT
};

// what the function of a menu of the shop returns. guess: the names
enum {
    SHOPMENU_LEAVE = 5,
    SHOPMENU_BACK = 6, // to the menu before
    SHOPMENU_STAY = 7
};

// something that the shop sells
struct shopitem_s {
    char name[64];
    char icon[48];
    unsigned short id;
    unsigned char kind; // SHOPITEM_*
    unsigned char bought; // whether it is
    int price;
    NUHSPECIAL special;
    NUHSPECIAL special1; // a second model, for some
};

// guess: the names of all
#define SHELF_PLACES 7
#define SHELF_CHOSEN 3 // the place in the middle of a shelf, where the thing that is chosen stands
#define CODE_LENGTH 6
#define CODE_CHARS 36 // letters and figures
#define SHOP_EXTRAS 10
#define MAX_CHEATCODES 64

#endif
