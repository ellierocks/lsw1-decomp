#ifndef LSW_QUICKBOLT_H
#define LSW_QUICKBOLT_H

#include "lsw/nu2types.h"
#include "lsw/vumath.h"

// a shot of a level in space
typedef struct {
    union {
        NUMTX mtx;
        VUVEC4 rows[4];
    };
    VUVEC4 velocity;
    float time;
    char pad54[0x4];
    int type;
    char pad5C[0x4];
} quickbolt_s;

// a list of such shots
typedef struct {
    quickbolt_s *bolts;
    int count;
    int last;
    char padC[0x4];
} quickboltinfo;

#endif
