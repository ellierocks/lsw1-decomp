#ifndef LSW_FORCEKINDS_H
#define LSW_FORCEKINDS_H

// guess: the names: so many a level can have
#define FORCE_OBJECTS 384
#define FORCE_STACKS 8

// What an object does when somebody uses the Force on it. The parts are moved onto each other along an axis
enum {
    FORCE_PLAIN = 0,
    FORCE_GROUP = 8, // its animation runs with those of its group
    FORCE_RETURN, // runs back by itself after a while
    FORCE_PART_UP,
    FORCE_TWIN, // a second model takes its place
    FORCE_PART_XPLUS = 20,
    FORCE_PART_XMINUS,
    FORCE_PART_DOWN,
    FORCE_PART_ZPLUS,
    FORCE_PART_ZMINUS,
    FORCE_BLOWUP,
    FORCE_PROXIMITY, // opens while somebody is near
};

#define FORCESTACK_MOVING 3
#define SMASH_BOLT 1
#define SMASH_BLAST 2
#define IS_PART(kind)                                                                                      \
    ((kind) == FORCE_PART_UP || (kind) == FORCE_PART_XPLUS || (kind) == FORCE_PART_XMINUS ||               \
     (kind) == FORCE_PART_DOWN || (kind) == FORCE_PART_ZPLUS || (kind) == FORCE_PART_ZMINUS)

#endif
