#ifndef LSW_NUDLISTTYPES_H
#define LSW_NUDLISTTYPES_H

#include "lsw/gsframe.h"
#include "lsw/nugscntypes.h"
#include "lsw/numtltypes.h"

// what the display list of a material last sent, so that the same is not sent again (nurndrstat.c)
typedef struct NURNDRSTAT_s {
    int field0;
    int field4;
    void *mpg; // the last program of VU1
    int tid;   // the last texture
    int field10;
    int field14;
    // guess: the names. The GameCube version counts here every change, so that a list sees whether what it sent still
    // holds
    int state_changes;
    short light_changes; // the lights alone
    short camera_changes;
} NURNDRSTAT;

// a material in a display scene, with its row of tags
typedef struct NUDISPLAYMTL_s {
    NUDISPLAYSCENE *scene;
    int ix; // its number there
    NURNDRSTAT *stat;
    DMATAG *tags;     // the tags that are always there
    DMATAG *first;    // where the tags begin that are added for one frame
    DMATAG *last;     // the last of those so far
    DMATAG *link;     // the tag in the row that leads to them
    char pad1C[0x8];
    DMATAG *next_tag; // where the next one is written
    char pad28[0x1C];
} NUDISPLAYMTL; // 0x44 bytes

// the materials of a display scene that have the same place in the order of drawing
typedef struct NUDISPLAYSORT_s {
    int order;
    void *tags; // the tags of its first material; each row leads to the next
    struct NUDISPLAYSORT_s *next;
    char padC[0x4];
    void *field10;
    char pad14[0x4];
    NUMTL *mtl; // a material whose stream takes the row to the renderer
    NUDISPLAYSCENE *scene;
    unsigned short nmtls;
    unsigned short first_mtl; // the number of the first material
} NUDISPLAYSORT; // 0x24 bytes

// packets with the lights for the three kinds of programs, one for the frame that is shown and one for the next
// evidence: the messages in nustream.c: light state buffer, specular state buffer, FX state buffer
typedef struct NUDISPLAYLIGHTS_s {
    void *lights[2];
    void *speculars[2];
    void *effects[2];
} NUDISPLAYLIGHTS;

// a thing that can be hidden: the numbers of its tags
typedef struct NUDISPLAYITEM_s {
    int nmtls;   // guess: the names of these two. The GameCube version marks these materials as shown
    int *mtl_ix;
    int *tag_ix;
} NUDISPLAYITEM;

#endif
