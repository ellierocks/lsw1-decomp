#ifndef LSW_SPACELEVEL_H
#define LSW_SPACELEVEL_H

#include "lsw/nu2types.h"
#include "lsw/nugscntypes.h"
#include "lsw/gameobject.h"
#include "lsw/vumath.h"
#include "lsw/quickbolt.h"

#define MAX_STARFIGHTERS 96 // on lines of their own
#define MAX_WINGS 8
#define WING_STARFIGHTERS 5
#define MAX_FLIGHT_SPLINES 256
#define MAX_QUICKBOLTS 256
#define MAX_FLIGHTS_DONE 256

// a line along which fighters fly
typedef struct flightspline_s {
    VUVEC4 points[64];
    int count;
    float time;
    float start_time; // time at the beginning of the level
    float interval; // between one fighter and the next; 0 for one only
    float length;
    float lengths[64]; // from the first point to this one
    int repeats; // so many fighters
    int repeats_left; // how often a ship still comes on it
    int target_id; // the line whose ship is shot at, or STARTARGET_*
    int id;
    int type;
    int unused528;
    char pad52C[4];
} flightspline_s;

// target_id of a flight line and its ships, if it isn't the id of a line. guess: the names
enum {
    STARTARGET_NONE = -1,
    STARTARGET_PLAYERS = -2,
    STARTARGET_AHEAD = -3 // it shoots straight ahead
};

typedef struct starfighter_s starfighter_s;

typedef struct spacelevel_s spacelevel_s;

// a fighter in space
struct starfighter_s {
    union {
        NUMTX mtx;
        VUVEC4 rows[4];
    };
    char pad40[0x20];
    VUVEC4 velocity;
    VUVEC4 offset; // from the middle of its wing
    VUVEC4 goal;
    VUVEC4 step;
    char padA0[0x10];
    VUVEC4 miss_axis; // it aims beside its target, turned round this
    int pitch;
    int yaw;
    char padC8[4];
    float miss; // by so much
    struct starfighterwing_s *wing;
    struct flightspline_s *spline;
    float along; // place on its line
    float aim_wait; // until it aims
    float fire_wait; // until the next shot
    float hit_time; // what is left of its tumbling after a hit
    float xspin;
    float zspin;
    float scale;
    float speed;
    float start_time; // when it starts on its line
    short mask; // layers of the model that are drawn
    short type;
    short target_id; // number of its target in the level's file; STARTARGET_NONE: none
    short has_target;
    starfighter_s *target;
    int id; // its number in its line
    int hit_points;
    int active;
    int pad114;
    int hits;
    int fired;
    int done;
    int missiles; // how many it has
};

// a flight of fighters that stay together
typedef struct starfighterwing_s {
    union {
        NUMTX mtx;
        VUVEC4 rows[4];
    };
    starfighter_s fighters[WING_STARFIGHTERS];
    VUVEC4 velocity;
    VUVEC4 screen_pos;
    VUVEC4 centre;
    char pad660[8];
    int active;
    int away;
    int colour;
    int dead;
    float time;
    float speed;
} starfighterwing_s;

// what a player aims at in space, and where that is on the screen
typedef struct SCREENTARGET {
    VUVEC4 start; // guess: the name
    VUVEC4 position;
    VUVEC4 unused20;
    VUVEC4 screen_position;
    short unused40;
    short active;
    char pad44[0x4];
    int colour;
    float unused4_c;
} SCREENTARGET;

// a step of the list that a level in space works off
typedef struct {
    int kind; // SPACEACTION_*
    float time;
} SPACEACTION;

// where that list stands
typedef struct {
    VUVEC4 pos;
    SPACEACTION *list;
    SPACEACTION *action;
    int next;
    int kind; // that of the action: SPACEACTION_*
    char pad20[4];
    float time;
    char pad28[4];
    struct spacelevel_s *level;
} spacelevelaction_s;

// what ShipDropCoins has counted already
typedef struct FLIGHTDONE {
    int id;
    float time;
} FLIGHTDONE;

// a level in space
struct spacelevel_s {
    SCREENTARGET targets[2]; // guess: the name
    starfighterwing_s wings[MAX_WINGS];
    spacelevelaction_s action;
    flightspline_s splines[MAX_FLIGHT_SPLINES];
    starfighter_s fighters[MAX_STARFIGHTERS];
    quickbolt_s shots[MAX_QUICKBOLTS];
    quickboltinfo bolts;
    VUVEC4 path_start;
    VUVEC4 path_end;
    VUVEC4 path;
    float path_length;
    float path_scale; // 1 over path_length
    float unused63718;
    float real_time; // where the music begins
    float time;
    float last_time;
    float rate; // how fast time runs
    float goal_speed;
    float speed;
    int ndone;
    FLIGHTDONE done[MAX_FLIGHTS_DONE];
};

// a pod of the computer
typedef struct PODRACER {
    union {
        NUMTX mtx;
        VUVEC4 rows[4];
    };
    VUVEC4 velocity;
    VUVEC4 goal;
    VUVEC4 movement;
    int pitch;
    int yaw;
    char pad78[0x4];
    float speed; // part of the line in a second
    flightspline_s *spline;
    float along;
    short character;
    float first_start;
    GameObject_s *creature;
    int active;
} PODRACER;

// guess: the names: so many there can be
#define POD_SPLINES 32
#define POD_RACERS 16
#define MAX_MINES 64

// the pod race
typedef struct PODRACELEVEL {
    flightspline_s splines[POD_SPLINES];
    PODRACER racers[POD_RACERS];
    float countdown; // to the start
    float time;
    float time_left; // of lap_time
    float lap_time;
    float max_lap_time;
    float lap_time_step; // so much longer after some attempts
    int nattempts_per_increment; // how many
    int nattempts; // so far
} PODRACELEVEL;

// a mine on the race track
typedef struct PODRACEMINE_s {
    int active;
    NUVEC position;
    float time; // since it was laid
    float scale; // it grows in its first moments
    unsigned short pitch;
    unsigned short yaw;
} PODRACEMINE_s;

// all mines of the race
typedef struct MINESYS_s {
    NUHSPECIAL obj;
    PODRACEMINE_s mines[MAX_MINES];
    float radius; // of the model
    float next_along; // where on the track the next one is laid
    void *no_mine_areas[10]; // AIAREA_s: the places "nomine_0" to "nomine_9"
    short no_mine_count;
    short debris;
    int part_type;
    float timer;
} MINESYS_s; // 0x748 bytes

#endif
