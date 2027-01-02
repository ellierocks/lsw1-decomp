#ifndef LSW_MAP_H
#define LSW_MAP_H

// guess: the names: selectmodemode: how far the choice between story and free play is
enum {
    SELECTMODE_CHOOSE,
    SELECTMODE_START, // the level
    SELECTMODE_LEAVE // back to the hub
};

// guess: the names: map_selectmode: what the cursor stands on
enum {
    SELECTMODE_STORY,
    SELECTMODE_FREE_PLAY
};

#endif
