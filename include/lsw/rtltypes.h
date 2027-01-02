#ifndef LSW_RTLTYPES_H
#define LSW_RTLTYPES_H

#include "lsw/nu2types.h"

// The kinds of lights, by the texts of edrtlDrawLightInfo
enum {
    RTL_NONE,
    RTL_AMBIENT,
    RTL_POINT,
    RTL_POINT_FLICKER,
    RTL_DIRECTIONAL,
    RTL_CAMDIR,
    RTL_POINT_BLEND,
    RTL_ANTILIGHT,
    RTL_JON_FLICKER,
};

// a light. type: RTL_AMBIENT and so on
typedef struct RTL_s {
    /* 0x00 */ NUVEC pos;
    /* 0x0C */ NUVEC dir;
    /* 0x18 */ NUVEC colour; // now: between on_colour and off_colour when it blinks
    /* 0x24 */ NUVEC on_colour;
    /* 0x30 */ NUVEC off_colour;
    /* 0x3C */ float radius; // full strength up to here
    /* 0x40 */ float falloff; // nothing from here on
    /* 0x44 */ float on_time; // how long it stays on, with a random part
    /* 0x48 */ float on_time_random;
    /* 0x4C */ float off_time; // the same for off
    /* 0x50 */ float off_time_random;
    /* 0x54 */ float timer; // for the two
    /* 0x58 */ unsigned char type;
               unsigned char off : 1;
               unsigned char casts_shadow : 1;
               unsigned char specular : 1;
               short angle_x;
    /* 0x5C */ short angle_y;
    /* 0x5E */ unsigned short assocs; // a bit for each group that it shines on; 0: all
    /* 0x60 */ unsigned short exclusions; // and for each that it doesn't
    /* 0x62 */ char pad62[0x2];
    /* 0x64 */ float flicker_time; // for RTL_POINT_BLEND: over so long it goes to on_colour; below 0: back
    /* 0x68 */ unsigned short user_id; // for the game to find it by; 0: none
    /* 0x6A */ unsigned short id;
    /* 0x6C */ float multiplier;
    /* 0x70 */ float blend_rate;
    /* 0x74 */ float blend; // 0 to 1
    /* 0x78 */ unsigned char group_id;
    /* 0x79 */ char pad79[0x3];
    /* 0x7C */ int unused7c[4];
} RTL; // 0x8C bytes

// the lights that shine on one thing, the brightest first; antilights take light away.
// The shadow turns from shadow_from to shadow_target while shadow_blend goes to 0
typedef struct RTLIDATA_s {
    /* 0x000 */ RTL *lights[3];
    /* 0x00C */ float levels[3]; // strength of each, the strongest first
    /* 0x018 */ RTL *ambients[3];
    /* 0x024 */ float ambient_levels[3];
    /* 0x030 */ RTL *antilights[3]; // these take light away
    /* 0x03C */ float antilight_levels[3];
    /* 0x048 */ int nantilights;
    /* 0x04C */ RTL *shadow_light;
    /* 0x050 */ NUVEC shadow_target; // where the shadow is to fall
    /* 0x05C */ float shadow_target_level;
    /* 0x060 */ NUVEC shadow_from; // where it fell when the light changed
    /* 0x06C */ float shadow_from_level;
    /* 0x070 */ float shadow_blend; // goes from 1 to 0 on the way between them
    /* 0x074 */ unsigned short shadow_light_id;
    /* 0x076 */ unsigned short unused76;
    /* 0x078 */ NUVEC colours[3];
    /* 0x09C */ NUVEC dirs[3];
    /* 0x0C0 */ NUVEC ambient;
    // not bytes: /GS of the Xbox version would guard the functions that have an RTLDATA on the stack
    /* 0x0CC */ int unused_cc[0x15];
    /* 0x120 */ float unused120;
    /* 0x124 */ NUVEC shadow_dir;
    /* 0x130 */ float shadow_level;
    // guess: the names. The lights with specular alone; the GameCube version adds them up
    /* 0x134 */ NUVEC specular_dir;
} RTLIDATA; // 0x140 bytes

// a light as the game keeps it, behind what the file has
typedef struct RTLDATA_s {
    /* 0x000 */ RTLIDATA data;
    /* 0x140 */ float specular_level;
} RTLDATA; // 0x144 bytes

// a fog: 32 of them in a file, 76 bytes each. guess: the names of the types of this file; the members have those of the
// menu
typedef struct {
    float start;
    float end;
    unsigned int colour;
    int blur;
    unsigned int haze_colour;
    int used; // guess: the name
    char pad18[4];
    float radius; // guess: the name
    NUVEC position; // guess: the name
    char pad2C[0x20];
} RTLFOG;

// guess: the name; how many lights a level can have
#define RTL_LIGHTS 128
#define RTL_FOGS 32

// a file: the lights and the fog of a level
typedef struct RTLFILE {
    unsigned int version; // guess: the name
    RTL lights[RTL_LIGHTS];
    RTLFOG fogs[RTL_FOGS];
} RTLSET;

#endif
