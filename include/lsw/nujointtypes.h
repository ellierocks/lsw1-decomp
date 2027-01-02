#ifndef LSW_NUJOINTTYPES_H
#define LSW_NUJOINTTYPES_H

#include "lsw/nu2types.h"

// a bone. guess: the bits of flags
typedef struct nujointdata_s {
    NUMTX orient;
    NUVEC locator_offset;
    char *name;
    unsigned char parent_ix;
    char flags; // BONE_LOCATOR
    char pad52[0xE];
} NUJOINTDATA;

// what a program adds to the pose of a bone
typedef struct nujointanim_s {
    float rx, ry, rz;
    float tx, ty, tz;
    float sx, sy, sz;
    short max_rx, max_ry, max_rz;
    short min_rx, min_ry, min_rz;
    unsigned char joint_id;
    char flags; // ADD_... and LIMIT_...
    char pad32[2];
} NUJOINTANIM;

#endif
