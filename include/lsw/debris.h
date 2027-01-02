#ifndef LSW_DEBRIS_H
#define LSW_DEBRIS_H

#include "lsw/debristypes.h"

/* What sets the instances of gamelib (debkeydata) in motion. guess: the names of the types. */
// what makes the pieces of an effect
typedef uv1deb *(*DEBRIS_GEN_FN)(debkeydatatype *instance, debinftype *kind, float time);

#define MAX(a, b) ((a) > (b) ? (a) : (b))

enum { DEBMAT_FOOTPRINT = 4 }; // in DebMat, beside those of debristypes.h: what MainRender gives NuRndrFootPrints

#endif
