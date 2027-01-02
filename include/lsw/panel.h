#ifndef LSW_PANEL_H
#define LSW_PANEL_H

// guess: the name; how many texts can fly at once
#define MAX_GAMEMESSAGES 64

// guess: the names: hints that the code shows or ends; the numbers are those of their texts
enum {
    HINT_PROTOCOL = 606, // panels of a protocol droid
    HINT_FORCEFREEZE = 619,
    HINT_ZIPUP = 628,
    HINT_ASTROMECH = 630, // panels of an astromech
    HINT_TELEPORT = 633,
};

#define GAMEMSGID_COINS 5 // GAMEMESSAGE_s.id: coins that fly to the total. guess: the name

#endif
