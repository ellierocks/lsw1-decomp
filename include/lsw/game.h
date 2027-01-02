#ifndef LSW_GAME_H
#define LSW_GAME_H

#include "lsw/nu2compiler.h"
#include "lsw/nu2types.h"
#include "lsw/gameobject.h"

// a shot
typedef struct bolt_s {
    GameObject_s *owner;
    NUMTX mtx;
    NUMTX draw_mtx;
    NUVEC pos; // where it is
    NUVEC start; // where it was made
    NUVEC velocity;
    NUVEC direction;
    float unused_x;
    float unused_y;
    float scale;
    float time; // how long it is there
    float speed;
    float life; // when it ends: at first the life it is given, then the moment in which it hits something
    float radius;
    float hit_radius;
    float cast_time; // until the next look at the terrain
    float cast_radius;
    unsigned int colour;
    short plat_id; // the platform that it will hit
    char hit_kind; // kind of terrain that it will hit; -1: none
    unsigned char active;
    unsigned char type;
    unsigned char one_sphere; // tests only the middle one of a character's three spheres
    char debris;
    unsigned char seen; // has been in the picture
    unsigned short flags;
    short i_obj;
    NUVEC low; // the box that it is in
    NUVEC high;
    NUVEC normal;
} bolt_s;

// a blast, that hurts everybody near it while it grows
typedef struct EXPLOSION {
    uint64 hurt; // who has been hurt, a bit for each
    GameObject_s *owner;
    void (*update)(struct EXPLOSION *blast);
    NUVEC pos;
    float radius;
    float time;
    float duration;
    unsigned short angle;
    char debris;
    char push;
} EXPLOSION;

#define STARS_FULL 1.0f
// A number from 0 up to count, without count itself. guess: the name
// codegen: a macro: the count is read behind the call
#define RANDOM_BELOW(count) (qrand() / (0xFFFF / (count) + 1))
#define DEFAULT_SOUND_VOLUME 10
#define MAX_BOLTS 32 // guess: the names
#define MAX_EXPLOSIONS 4

#endif
