#ifndef LSW_GAMESAVE_H
#define LSW_GAMESAVE_H

#include "lsw/nu2compiler.h"

// the options of the menu
typedef struct OptionsState {
    unsigned char vibration; // guess: the names of all here
    unsigned char surround;
    unsigned char sound_volume; // the three volumes go from 0 to 10
    unsigned char music_volume;
    unsigned char volume; // of both together
    unsigned char music;
    char screen_x; // where the picture is on the screen
    char screen_y;
    unsigned char invert_y;
    char pad9[3];
} OptionsState;

// guess: the names of the two structures and of all their members
typedef struct AREASAVE {
    unsigned char open;
    unsigned char complete;
    unsigned char super_kit; // its piece of the super kit has been won
    unsigned char mini_kit; // all pieces of the mini kit have been found
    unsigned char mini_kit_pieces;
    char pad5;
    char pad6;
    char pad7;
} AREASAVE;

// a saved game
typedef struct GAMESAVE {
    unsigned char unused0;
    unsigned char difficulty;
    unsigned char super_kit_pieces;
    unsigned char shown_doors; // the way to the episodes has been shown
    OptionsState options;
    unsigned short level_mini_kits[128]; // a bit for each piece of the level that has been found
    AREASAVE areas[22];
    uint64 bought_items[1]; // what the shop has sold, a bit for each: the first shelf, the characters and the extras
    uint64 bought_kinds[1];
    unsigned short bought_extras;
    char pad1D2[6];
    unsigned int collected[5]; // a bit for each kind of character
    unsigned int unlocked[5]; // a bit for each kind that a code has given
    unsigned int extras; // a bit for each extra that can be used
    int coins;
    unsigned int hints[2]; // a bit for each hint that has been shown
} GAMESAVE;

#endif
