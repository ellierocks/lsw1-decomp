#ifndef LSW_SFX_H
#define LSW_SFX_H

typedef struct MUSICPAIR_s MUSICPAIR_s;

typedef struct MUSICPAIRRESTORE_s MUSICPAIRRESTORE_s;

typedef struct AMBIENTMUSIC_s AMBIENTMUSIC_s;

// guess: the names: the kinds of PlayJumpSfx
enum {
    JUMPSFX_JUMP,
    JUMPSFX_JUMP2, // the second jump, in the air
    JUMPSFX_BACKFLIP,
    JUMPSFX_LUNGE,
    JUMPSFX_SLAM
};

// guess: the names: the kinds of PlayLandSfx
enum {
    LANDSFX_LAND,
    LANDSFX_LUNGE,
    LANDSFX_SLAM,
    LANDSFX_ANGRY // Grievous
};

// the two pieces of an area; the numbers are TRACK_...
struct MUSICPAIR_s {
    short quiet;
    short action;
    int count; // of starts
    float starts[5]; // where the piece for the action begins, in turn; in seconds
};

// what is played after the music of a cut scene
struct MUSICPAIRRESTORE_s {
    short cut; // -1 ends the list
    short quiet;
    short action;
    short ambient;
    short under_attack;
    int *flag; // is set when it plays
};

// what is played instead of a piece when the music is off
struct AMBIENTMUSIC_s {
    short music; // -1 ends the list
    short ambient;
};

#endif
