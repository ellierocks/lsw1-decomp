#ifndef LSW_NUFADEOBJ_H
#define LSW_NUFADEOBJ_H

#include "lsw/nu2types.h"
#include "lsw/nugscntypes.h"
#include "lsw/terraintypes.h"

/* Objects that stand at many places and fade with the distance (nufadeobj.c). The names NuFadeObj... are from the Mac
   demo, but
   for NuFadeObjAddObjects and the members. guess: these. */
#define FADE_GROUPS 64

// The same for an object that does not move but is a platform: only at the places where somebody is
typedef struct NuFadeObject {
    short used;
    short collides;
    NUGSCENE *scene;
    NUDISPLAYSPECIAL *display;
    TERRSET *terrain;                                   // the terrain that its platforms belong to
    short instance;                                     // the number of the instance in its scene
    NUMTX *matrices;
    short *platforms;                                   // one for each place; -1: none now
    float x;
    float y;
    float z;
    char drawn;
    char near;
    short count;
    float radius2;
    float fade_start;
    float fade_end;
    float reach2;
    float fade_range;
} NuFadeObject;

#endif
