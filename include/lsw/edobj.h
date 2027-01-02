#ifndef LSW_EDOBJ_H
#define LSW_EDOBJ_H

#include "lsw/nu2types.h"
#include "lsw/edbits.h"

#define EDOBJ_MAX_WAYPOINTS 8

// an object that moves, with debris and sounds. The members have the names of the menus
typedef struct {
    int special;
    float anim_speed;
    int oscillate;
    int repeating;
    float anim_pause; // at the ends of its way
    int nwaypoints;
    int total_time; // the sum of waypoint_times
    int nparticles;
    int nsounds;
    int start_offset;
    int platinst; // its platform, or -1
    NUVEC waypoints[EDOBJ_MAX_WAYPOINTS];
    float waypoint_speeds[EDOBJ_MAX_WAYPOINTS];
    NUVEC waypoint_rots[EDOBJ_MAX_WAYPOINTS]; // in radians
    int waypoint_times[EDOBJ_MAX_WAYPOINTS];
    int switch_type;
    int switch_id;
    float switch_var; // how near, or how long it still goes
    float switch_delay;
    char particle_names[EDITOR_MAX_PARTICLES][EDITOR_EFFECT_NAME];
    int particle_types[EDITOR_MAX_PARTICLES];
    int particle_rates[EDITOR_MAX_PARTICLES];
    int particle_only_moving[EDITOR_MAX_PARTICLES];
    NUVEC particle_offsets[EDITOR_MAX_PARTICLES];
    short particle_rotz[EDITOR_MAX_PARTICLES];
    short particle_roty[EDITOR_MAX_PARTICLES];
    float last_time; // where it was in its way; less than 0 on the way back
    char sound_names[EDITOR_MAX_SOUNDS][EDITOR_EFFECT_NAME];
    int sound_types[EDITOR_MAX_SOUNDS];
    int sound_repeats[EDITOR_MAX_SOUNDS]; // 1: again and again, after sound_times
    float sound_times[EDITOR_MAX_SOUNDS];
    NUVEC sound_offsets[EDITOR_MAX_SOUNDS];
    float player_grav;
    float tension;
    float damping;
} EDOBJECT;

#endif
