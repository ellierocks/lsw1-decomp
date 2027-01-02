#ifndef LSW_LEVELDATA_H
#define LSW_LEVELDATA_H

#include "lsw/nu2compiler.h"
#include "lsw/nu2types.h"
#include "lsw/nugscntypes.h"
#include "lsw/gamesave.h"

// guess: the names of the three
#define LEVEL_COUNT 127
#define MAX_CHANGED_OBSTACLES 256 // that are remembered. guess: the name
#define CHAIN_COUNT 64 // of obstacles that work one after the other
#define CHAIN_PHASES 127 // the phases that a chain can have

struct OBSTACLE_s;

/* What the game knows of each level, area and episode before it loads anything. The settings of a level begin with the
   values
   of the table and change with its text file (config.c): the members have the names of the file's words.
   guess: the names of the structures. */
// the flags of a level
#define LEVELFLAG_CONFIGURED 1 // guess: the name: its text file has been read
#define LEVELFLAG_HAS_PLAYERS 2 // guess: the name
#define LEVELFLAG_HAS_TERRAIN 8 // guess: the name
#define LEVELFLAG_SPACE_BASED 0x20 // space_based
#define LEVELFLAG_STATUS 0x4000 // guess: the name: the "Status" levels, which show the score of an area
// the flags of an area; guess: the names
#define AREAFLAG_VEHICLES 1 // see VehicleArea
#define AREAFLAG_ENDING 4 // the end of episode III, which is not played

// how far one sees, the fog, and the colours behind it all at the top and at the bottom
typedef struct LEVELVIEW { // guess: the name
    float near_clip;
    float far_clip;
    float fog_near;
    float fog_far;
    unsigned char fog_r;
    unsigned char fog_g;
    unsigned char fog_b;
    unsigned char fog_a;
    unsigned char back_r_top;
    unsigned char back_r_bottom;
    unsigned char back_g_top;
    unsigned char back_g_bottom;
    unsigned char back_b_top;
    unsigned char back_b_bottom;
} LEVELVIEW;

// a level: its files, its functions, its light and its camera
typedef struct LEVELDATA {
    int name_id; // guess: the name: a text; -1 for none
    unsigned int flags;
    char *folder; // guess: the names of these three
    char *file;
    void *characters; // which ones to load when the level is in no area
    void *unused14;
    void (*init)(void);
    void (*reset)(void);
    void (*update)(void);
    void (*always_update)(void);
    void (*draw)(void); // guess: the name
    void (*panel)(void);
    char *cut_scenes; // guess: the name: -1 ends them
    char players[8]; // guess: the name: the characters of the story; -1 ends them
    short music; // guess: the name
    short pair_music; // guess: the name: the other track of its pair in MusicPairData, or -1; nothing reads it
    char start_cut_scene; // guess: the name: the one to begin with, or -1
    unsigned char mip_map_mode;
    unsigned char blob_shadow_alpha;
    unsigned char play_type; // 0 default, 1 in, 2 pivot, 3 circle, 4 twist
    char area; // guess: the names of these three: -1 when it is in none
    char index_in_area; // -1: of no area
    short next_level;
    LEVELVIEW view;
    float current_speed;
    NUVEC start;
    float cam_pos_seek; // how fast the camera follows
    float cam_ang_seek; // how fast it turns
    float far_clip_hack; // for nucamera_farclip_hack
    float blob_shadow_fade_near;
    float blob_shadow_fade_far;
    float reflect_range;
    float burnout_threshold; // from this brightness on light runs over its edges
    float burnout_intensity;
    float burnout_flare;
    float cam_tilt; // how much the picture leans with the player; 0: not
    unsigned char water_ripple_start_r;
    unsigned char water_ripple_start_g;
    unsigned char water_ripple_start_b;
    unsigned char water_ripple_start_a;
    unsigned char water_ripple_end_r;
    unsigned char water_ripple_end_g;
    unsigned char water_ripple_end_b;
    unsigned char water_ripple_end_a;
    float water_ripple_life;
} LEVELDATA;

// a chapter of the story, or another place with levels of its own
typedef struct AREADATA {
    short *levels; // guess: the names of all here: -1 ends them
    short *characters; // which ones to load for it; -1 ends them
    unsigned char *free_play_characters; // pairs of kinds of characters; 255 ends them
    unsigned char *rewards; // the characters it unlocks; 255 ends them
    char *folder;
    char *mini_kit; // the vehicle that its mini kit is a model of
    unsigned int story_coins; // so many are needed in the story
    unsigned int free_play_coins; // and in Free Play
    char *door_name; // the names of things on the map: the obstacles of its door,
    char *control_name;
    char *mini_kit_cam_name; // the way of the camera to its mini kit
    short name_id; // texts; -1 for none
    short mini_kit_name_id;
    short story_id; // a text too
    unsigned char flags; // AREAFLAG_*
    unsigned char mini_kit_pieces;
    char *lock_name; // and the lock of its door
    short map_object; // which object of the map is its mini kit
    unsigned char level_count;
    char episode; // -1 for none
    char part; // the number in the episode
    char pad3D[0x3];
    AREASAVE *save;
    struct OBSTACLE_s *door; // on the map: the door to it
    struct OBSTACLE_s *control; // and the machine that opens it
    NUHSPECIAL lock[2]; // what is shown for an open and for a closed door
    NUGSPLINE *mini_kit_cam; // from where the camera looks at its model
} AREADATA;

// a film, and the chapters that it has
typedef struct EPISODEDATA {
    short title_id; // guess: the names of all here: texts, -1 for none
    short name_id;
    char areas[8]; // -1 ends them
    unsigned char area_count;
    char padD[3];
} EPISODEDATA;

// the force objects that stand on each other
typedef struct LEVELSTACK { // guess: the names of these two and of all their members
    short objects[8]; // their numbers from the bottom, -1 for none
    unsigned char count;
} LEVELSTACK;

// what has been done in a level of the area, so that it is still done when one comes back
typedef struct LEVELPROGRESS {
    int flags; // set and read by the scripts (Action_SetLevelFlag)
    uint64 creatures; // a bit for each object with ai.spawn_state AISPAWN_NO_MORE
    unsigned char object_flags[64]; // the same for each object (Action_SetFlag)
    int64 taken_pickups[4]; // a bit for each that is gone
    unsigned short minikits; // the pieces that have been found
    uint64 changed_obstacles[MAX_CHANGED_OBSTACLES / 64]; // a bit for each that isn't as it was
    unsigned char chain_phases[CHAIN_COUNT]; // the phases of the chains of obstacles
    unsigned int turrets; // the ones that are destroyed
    uint64 used_force[4]; // the force objects that are done
    char pad100[0x10];
    uint64 blown_up_force[4]; // a bit for each Force object
    char pad130[0x10];
    LEVELSTACK stacks[8]; // what lies on the stacks
    unsigned int been_there : 1;
} LEVELPROGRESS;

#define MAX_AREA_LEVELS 18 // guess: the name

#endif
