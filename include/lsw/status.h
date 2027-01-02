#ifndef LSW_STATUS_H
#define LSW_STATUS_H

#include "lsw/nu2types.h"
#include "lsw/nugscntypes.h"
#include "lsw/gameobject.h"

// STATUSPACKET_s.steps: what the screen shows one after the other. guess: the names
enum {
    STATUSSTEP_SUPER_KIT = 1, // all coins of the area were found: a piece of the big kit
    STATUSSTEP_BUILD_UP, // how many of the coins were found
    STATUSSTEP_COINS,
    STATUSSTEP_MINI_KIT,
    STATUSSTEP_COLLECT, // the new characters, one by one
    STATUSSTEP_COLLECTION, // all characters, until they are gone
    STATUSSTEP_EPISODES_OPEN, // episodes 2 and 3 can be played now
    STATUSSTEP_BONUS_OPEN, // the bonus area can be played now
    STATUSSTEP_TO_BE_CONTINUED,
    STATUSSTEP_PROMPT, // the choice where to go on
    STATUSSTEP_PROMPT_AWAY,
    STATUSSTEP_SAVE,
    STATUSSTEP_LEAVE,
    STATUSSTEP_EPISODE_1_DONE,
    STATUSSTEP_EPISODE_2_DONE,
    STATUSSTEP_EPISODE_3_DONE,
    STATUSSTEP_COUNT
};

// guess: the name; how many pieces a mini kit has at most
#define MAX_KITPARTS 10

// the screen after a level: what was won, and how far the count is
typedef struct STATUSPACKET_s {
    unsigned char players;
    unsigned char coins_done; // the players whose coins have been counted
    unsigned char freeplay;
    unsigned char build_up_done;
    unsigned char can_choose; // after it one goes on to the next area or back to the diner
    char area;
    char next_area; // -1 for none
    unsigned char minikit_pieces;
    unsigned char minikits;
    char episode;
    char episode_area; // number of the area in its episode
    unsigned char step_count; // of the steps that follow
    union { short characters[2]; struct { short character1; short character2; }; };
    char unused10;
    char pad11[0x7];
    int coins[2]; // of the players
    int coins_left[2]; // as coins at the beginning: whether there were any
    int *coin_total; // where the coins are added
    float area_time;
    char steps[0x14]; // STATUSSTEP_..., -1 ends
    float time;
    float duration; // how long the step takes
    unsigned char is_player[2];
    unsigned char step;
    // of the step: COINSPART_..., KITPART_..., BUILDUPPART_...; in STATUSSTEP_COLLECT the character and 1
    unsigned char part;
    unsigned char unused50;
    unsigned char save_state; // STATUSSAVE_...
    unsigned char choice; // 0: the next area, 1: the hub
    unsigned char mini_kit_done; // it is complete now
    float coins_found; // by both players
    float coins_needed; // for the whole bar
    float percent;
    int new_minikits;
    char pad64[0x4];
    unsigned char first_time; // the area was not complete before
    char pad69[0x3];
    PADSHAKE rumbles[2];
} STATUSPACKET_s;

// guess: the name: where a piece of the kit stands on the panel
typedef struct {
    NUMTX mtx;
    NUHSPECIAL *special;
    int active;
} KITPART_s;

#endif
