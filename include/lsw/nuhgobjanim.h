#ifndef LSW_NUHGOBJANIM_H
#define LSW_NUHGOBJANIM_H

#include "lsw/nu2types.h"

// the weights of the blend shapes of one layer
typedef struct DEFORMERWEIGHTSARRAY_s {
    char pad0[0x8];
    float blend_factors[1];
} DEFORMERWEIGHTSARRAY;

// guess: the name; the parameters are the demo's. It may change the matrix of the root. moved, moved2: how far each of
// the two animations moves it
// (moved2 is 0 for one animation); located: how far its turn moves the place of the locator
typedef void ROOTMOVEDFN(NUMTX *m, void *data, NUVEC *moved, NUVEC *moved2, NUVEC *located, float blend);

#endif
