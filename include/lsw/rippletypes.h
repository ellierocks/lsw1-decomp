#ifndef LSW_RIPPLETYPES_H
#define LSW_RIPPLETYPES_H

#include "lsw/nu2types.h"
#include "lsw/numtltypes.h"
#include "lsw/ripplecolour.h"

// flags say what changes with the time: 1 the size, 2 alpha, 4 the colour, 8 the place
typedef struct RIPPLE_s {
    /* 0x00 */ NUMTX mtx;
    /* 0x40 */ NUVEC velocity;
    /* 0x4C */ NUMTL *mtl;
    /* 0x50 */ float size;
    /* 0x54 */ float start_size;
    /* 0x58 */ float end_size;
    /* 0x5C */ RIPPLECOLOUR colour;
    /* 0x60 */ RIPPLECOLOUR start_colour;
    /* 0x64 */ RIPPLECOLOUR end_colour;
    /* 0x68 */ float time;
    /* 0x6C */ float duration;
    /* 0x70 */ float delay;
    /* 0x74 */ unsigned short flags;
    /* 0x76 */ char pad76[0x2];
    /* 0x78 */ struct RIPPLE_s *next;
    /* 0x7C */ struct RIPPLE_s *prev;
} RIPPLE; // 0x80 bytes

// the ripples of a surface of water
typedef struct RIPPLESET_s {
    /* 0x00 */ unsigned short max;
    /* 0x02 */ unsigned short count;
    /* 0x04 */ RIPPLE *items;
    /* 0x08 */ RIPPLE *free;
    /* 0x0C */ RIPPLE *newest;
    /* 0x10 */ RIPPLE *oldest;
} RIPPLESET; // 0x14 bytes

#endif
