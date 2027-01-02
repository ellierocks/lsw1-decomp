#ifndef LSW_EFFECTS_H
#define LSW_EFFECTS_H

#include "lsw/nu2types.h"
#include "lsw/gameobject.h"

typedef struct streak_s streak_s;

typedef struct streakhdr_s streakhdr_s;

// a member of a chain; a chain; the pointer of somebody else to a chain
struct streak_s {
    streak_s *next;
    streak_s *previous;
    NUVEC pos;
    NUVEC pos2;
    NUVEC tangent;
    NUVEC tangent2;
    NUVEC curve[7];
    NUVEC curve2[7];
    int steps;
    float life;
};

struct streakhdr_s {
    streakhdr_s *next;
    streakhdr_s *previous;
    streak_s *first;
    unsigned short index;
    unsigned char reflect;
    int fresh;
    streakhdr_s **user;
    unsigned int colour;
    GameObject_s *owner;
};

#endif
