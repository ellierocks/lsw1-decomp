#ifndef LSW_VUMATH_H
#define LSW_VUMATH_H

#include "lsw/nu2compiler.h"

typedef ALIGNED(16) struct { // its functions turn the stack to 16 bytes for them (measure, 0x00015220)
    int64 low; // guess: the types; what holds a VUVEC4 stands at every 8 bytes
    int64 high;
} VUVEC;

typedef union {
    VUVEC vu;
    float f[4];
} VUVEC4;

#define vu_identity(matrix) NuMtxSetIdentity((NUMTX *)(matrix))
#define vu_copy_matrix(result, matrix) (*(NUMTX *)(result) = *(NUMTX *)(matrix))
#define vu_origin(result) vu_set(result, 0.0f, 0.0f, 0.0f, 0.0f) // w too: Action_CreatePod

#endif
