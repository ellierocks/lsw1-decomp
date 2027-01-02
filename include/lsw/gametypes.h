#ifndef LSW_GAMETYPES_H
#define LSW_GAMETYPES_H

#include "lsw/nu2types.h"

// a clock of the game: ResetTimer and UpdateTimer (levels.c)
typedef struct TIMER_s {
    float time; // in seconds
    float last_time; // one frame ago
    float part; // what is past a whole second
    unsigned int frame; // the number of frames
} TIMER_s; // 0x10 bytes

// a side of the box in which the players have to stay
typedef struct PLAYPLANE {
    NUVEC point;
    NUVEC normal;
} PLAYPLANE; // 0x18 bytes

// something that the shop sells as an extra, and that the menu of the cheats switches on
typedef struct CHEAT_s {
    unsigned short name_id; // of its name in TTab
    unsigned char on; // switched on
    char pad3[0x1];
    char *code; // what the player types in to have it
    int price;
    char *icon;
} CHEAT_s; // 0x10 bytes

// the places in Cheat[]
// guess: the names: by what each one does
enum {
    CHEAT_INVINCIBLE,
    CHEAT_SILHOUETTES,      // no light falls on the characters
    CHEAT_PURPLE,           // every lightsabre is purple
    CHEAT_MOUSTACHES,
    CHEAT_DETECTOR,         // sparks show where the pieces of the minikit are
    CHEAT_MUGS,             // mugs for lightsabres and blasters
    CHEAT_BRUSHES,          // brushes for lightsabres
    CHEAT_BIG_BLASTERS,
    CHEAT_CLASSIC_BLASTERS,
    CHEAT_SILLY_BLASTERS
};

// guess: the name; a character that can be collected
typedef struct COLLECTID_s {
    unsigned char id; // CHAR_*; 255 ends the list
    unsigned char kind; // COLLECT_*. guess: the name
    short area; // that must be complete, -1: none
    int price;
    char *code; // what the player types in to have it
} COLLECTID_s; // 0xC bytes

// guess: the name; what a kind of ground or water does (TerSurface, TerLayer)
typedef struct TERSURFACE_s {
    float speed; // how fast one walks on it
    char pad4[0x2];
    unsigned short flags;
} TERSURFACE_s; // 0x8 bytes

// guess: the name; a hint, which is a text and an icon for some seconds
typedef struct HINT_s {
    short text; // -1 ends the list
    unsigned short flags; // HINTF_ONCE
    float time; // how long it stays, 0: until it is taken away
    float delay; // how long it doesn't come again
    float wait; // what is left of delay
} HINT_s; // 0x10 bytes

// guess: the name; who goes from the map into an area
typedef struct MAPPACKET_s {
    short characters[2]; // CHAR_*, -1: none
    unsigned char active[4]; // whether the player takes part; two of them are used
} MAPPACKET_s; // 0x8 bytes

#endif
