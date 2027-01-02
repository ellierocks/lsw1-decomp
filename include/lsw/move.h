#ifndef LSW_MOVE_H
#define LSW_MOVE_H

#include "lsw/nu2types.h"
#include "lsw/nugscntypes.h"
#include "lsw/gameobject.h"

typedef struct SHOVEOBJECT_s SHOVEOBJECT_s;

typedef struct SHOVEOBJECTSYS_s SHOVEOBJECTSYS_s;

typedef struct TRANSFER_s TRANSFER_s;

// guess: the names: which jumps JumpCode lets a character do
enum {
    JUMPF_ON_LANDING = 0x1, // a higher one right after a landing
    JUMPF_FLIPS = 0x2, // backwards
    JUMPF_GLIDES = 0x4, // an astromech
    JUMPF_IN_AIR = 0x8, // a second one in the air
    JUMPF_HOPS = 0x10, // it jumps along by itself
};

// guess: the names: how ShootCode takes the weapon out and away
enum {
    SHOOTMODE_IN_HAND, // it always is there
    SHOOTMODE_ANIMATED,
    SHOOTMODE_AT_ONCE,
};

// an object that a character pushes along
struct SHOVEOBJECT_s {
    NUHSPECIAL *special;
    NUVEC pos;
    float radius;
    short plat_id;
};

#define SHOVE_OBJECTS 64 // guess: the name

// all objects of a level that can be pushed
struct SHOVEOBJECTSYS_s {
    SHOVEOBJECT_s objects[SHOVE_OBJECTS];
    int count;
};

// a player goes over into another character: the lights that fly from one to the other
struct TRANSFER_s {
    GameObject_s *to;
    NUVEC points[3];
    float parts[3];
    float time;
};

#endif
