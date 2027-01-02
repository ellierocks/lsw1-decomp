#ifndef LSW_NUVTXTYPES_H
#define LSW_NUVTXTYPES_H

#include "lsw/nu2types.h"

// a vertex in the world with one texture
typedef struct NUVTX_TC1_s {
    /* 0x00 */ NUVEC pnt;
    /* 0x0C */ NUVEC nrm;
    /* 0x18 */ int diffuse;
    /* 0x1C */ float tc[2];
} NUVTX_TC1; // 0x24 bytes

#endif
