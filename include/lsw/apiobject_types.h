#ifndef LSW_APIOBJECT_TYPES_H
#define LSW_APIOBJECT_TYPES_H

#include "lsw/nu2compiler.h"
#include "lsw/nu2types.h"

struct APIOBJECT_s;

/* The things that move in a level, their animations and their particles. */
// an animation of a character: its file, and how it is played
typedef struct {
    char *name; // guess: the names of these three: the list ends where there is none
    short index;
    unsigned char priority;
    unsigned short flags; // ANIMLIST_*
    unsigned char minreps; // repeats of an animation of waiting, at the least
    unsigned char maxreps; // and at the most
    float blend_in; // frames
    float blend_out;
    float fps; // the names from here on: what the text of the character calls them
    float speedmul_speed; // the speed of the object at which it runs at fps; 0: always
    float speedmul_maxfps; // or the least, if it is below 0; 0: no limit
    float move_speed;
    float frames[4]; // guess: when a foot is on the ground
    NUVEC root; // how far the animation moves the figure
} ANIMLIST_s;

#define ANIMLIST_CYCLE 2
#define ANIMLIST_TRANSLATE 0x20 // its root moves the object
#define ANIMLIST_NO_HEADTURN 0x40
#define ANIMLIST_CAN_PLAY_BACKWARDS 0x80
#define ANIMLIST_TRANSLATE_Y 0x200 // guess: the name: upwards too
#define API_OBJECTS 64 // guess: the name: how many a level can have

// who sees whom
typedef struct {
    uint64 of[API_OBJECTS]; // guess: the name: for each object a bit for each other
} APIOBJECTSIGHT;

// all objects of a level
typedef struct {
    int size; // guess: the names of all here
    struct APIOBJECT_s *first;
    APIOBJECTSIGHT seen; // for each object a bit for each other that it can see
    int next; // guess: the names of these two: the pair whose turn it is
    int next_other; // whose turn it is to be looked for
    union {
        uint64 flags; // guess: the name
        unsigned int dont_raycast_los : 1; // nothing stands in the way (Action_DontRaycastLOS)
    };
} APIOBJECTSYS_s;

// an animation in memory; characters with the same one share it
typedef struct {
    char name[0x30]; // guess: the names of these two
    void *anim;
} LOADEDANIM;

// a list of characters, from the parameters of APILoadCharacterModels in the Mac demo; 255 ends it
typedef struct APICHARACTERMODELLIST {
    unsigned char character_id;
    unsigned char animated; // guess: the name: its animations are loaded too; in PlrList: a vehicle
} APICHARACTERMODELLIST; // 0x2 bytes

// an effect of an animation; the members and the flags: what the text of the character (effect_start ... effect_end)
// calls them
typedef struct ANIMEFFECT_s {
    short character; // CHAR_*, -1: the end
    short debris;
    short anim_index; // the animation that it belongs to
    unsigned char bits_on; // flags that it sets for the character
    unsigned char bits_off; // and clears
    float frame;
    float frame2; // for ANIMEFFECT_TIMING_BETWEEN: from frame up to here; 1: up to the end
    float particle_rate; // for a frame, or for a second if flags has ANIMEFFECT_PER_SECOND
    int flags; // ANIMEFFECT_*
    unsigned short locators; // a bit for each
    unsigned char random;
    unsigned char num_particles;
    float rumble;
    float buzz;
    float judder; // of the camera
    short sfx;
    unsigned short surfaces; // a bit for each kind
    float min_val; // or the volume, if flags has ANIMEFFECT_VOLUME
    float max_val;
} ANIMEFFECT_s;

// makes a footprint; guess: the name
typedef void ANIMEFFECTFOOTPRINT(void *place, struct APIOBJECT_s *object, int left, int no_locator);

typedef void APIOBJECTSMEET(struct APIOBJECT_s *a, struct APIOBJECT_s *b);

#endif
