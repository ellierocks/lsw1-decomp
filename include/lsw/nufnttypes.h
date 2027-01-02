#ifndef LSW_NUFNTTYPES_H
#define LSW_NUFNTTYPES_H

#include "lsw/numtltypes.h"

// where a letter stands in the picture, from 0 to 1, and its size
typedef struct NUFNTCHAR_s {
    /* 0x00 */ float x1;
    /* 0x04 */ float y1;
    /* 0x08 */ float x2;
    /* 0x0C */ float y2;
    /* 0x10 */ unsigned char w;
    /* 0x11 */ unsigned char h;
} NUFNTCHAR; // 0x14 bytes

#define NO_GLYPH 0xFF // the number of a letter that the font lacks

typedef struct NUFNT_s {
    /* 0x000 */ char pad0[0x8];
    // hi as a part of the picture. evidence: the Windows version writes a font as text: "Normalised Height", ...
    /* 0x008 */ float norm_hi;
    /* 0x00C */ short hi;
    /* 0x00E */ char version;
    /* 0x00F */ char nualloced; // evidence: the name: the same text
    /* 0x010 */ float norm_bi;
    /* 0x014 */ short bi;
    /* 0x016 */ short gap;
    /* 0x018 */ NUMTL *mtl;
    /* 0x01C */ int nchars;
    /* 0x020 */ unsigned char chrix[256]; // the number of each letter
    /* 0x120 */ NUFNTCHAR chars[1];
} NUFNT; // 0x134 bytes

#endif
