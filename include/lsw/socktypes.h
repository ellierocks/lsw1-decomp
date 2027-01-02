#ifndef LSW_SOCKTYPES_H
#define LSW_SOCKTYPES_H

#include "lsw/nu2types.h"
#include "lsw/nugscntypes.h"

#define SOCK_COUNT 32 // guess: the name: so many in a level

// two angles, 0x10000 is a turn
typedef struct SOCKANGLES_s {
    /* 0x00 */ unsigned short x;
    /* 0x02 */ unsigned short y;
} SOCKANGLES; // 0x4 bytes

// the part of a sock between two of its points; start is how far along the sock it begins
typedef struct SOCKFRAME_s {
    /* 0x00 */ NUVEC boxlow;
    /* 0x0C */ NUVEC boxhigh;
    /* 0x18 */ NUVEC normals[6]; // the way its sides look
    /* 0x60 */ NUVEC low;
    /* 0x6C */ NUVEC high;
    /* 0x78 */ float length;
    /* 0x7C */ float start;
} SOCKFRAME; // 0x80 bytes

// what is special about a sock. Most are words of the level's text (SockSysConfigure)
enum SOCK_FLAGS {
    SOCK_FLAT = 0x1,              // guess: the name; no floor: the splines c or d are missing
    SOCK_MID_FORCE_Y = 0x2,
    SOCK_MID_FORCE_XZ = 0x4,
    SOCK_MID_FORCE_DOWN = 0x8,
    SOCK_Y_LIMITS = 0x20,
    SOCK_MOVE_ANGLE = 0x40,
    SOCK_CAM_BEHIND = 0x80,
    SOCK_PLAYER_DRIFT = 0x100,
    SOCK_OFF = 0x200,             // by SockOn and SockOff
    SOCK_CAM_SCALE_LATERAL = 0x800
};

// a sock: its splines have the same number of points. a, b, c and d are the corners of the tube, cam is the way of the
// camera. The settings have
// the names of the level's text
typedef struct SOCK_s {
    /* 0x00 */ NUGSPLINE *cam; // the camera's rail
    /* 0x04 */ NUGSPLINE *a;
    /* 0x08 */ NUGSPLINE *b;
    /* 0x0C */ NUGSPLINE *c;
    /* 0x10 */ NUGSPLINE *d;
    /* 0x14 */ NUGSPLINE *mid; // the middle of the way
    /* 0x18 */ NUGSPLINE *left;
    /* 0x1C */ NUGSPLINE *right;
    /* 0x20 */ NUGSPLINE *look; // where the camera looks
    /* 0x24 */ NUGSPLINE *lateral; // sideways way of the camera
    NUGSPLINE *trackin;
    /* 0x28 */ unsigned short count;
    /* 0x2A */ unsigned char exists;
    /* 0x2B */ unsigned char loop;
    /* 0x2C */ SOCKFRAME *frames;
    /* 0x30 */ SOCKANGLES *angles;
    /* 0x34 */ SOCKANGLES *mid_angles;
    /* 0x38 */ NUVEC low;
    /* 0x44 */ NUVEC high;
    /* 0x50 */ NUVEC centre;
    /* 0x5C */ float radius;
    /* 0x60 */ unsigned short flags;
    /* 0x62 */ char pad62[0x2];
    /* 0x64 */ unsigned char type;
    /* 0x65 */ unsigned char cam_segments_ahead; // the camera runs so many pieces ahead
    /* 0x66 */ unsigned short move_angle; // 0x10000 is a turn
    /* 0x68 */ float current_speed; // for rails that carry one along
    /* 0x6C */ float mid_range_inner; // so close to the middle nothing draws one back
    /* 0x70 */ float mid_range_outer; // from here on with full strength
    /* 0x74 */ float mid_force_yscale;
    /* 0x78 */ float cam_look_ratio; // as it was set; look_ratio follows the width of the sock
    /* 0x7C */ float cam_look_ratio_y;
    /* 0x80 */ float look_ratio;
    /* 0x84 */ float look_ratio_y;
    /* 0x88 */ float campos_seek; // how fast the camera moves
    /* 0x8C */ float camang_seek; // how fast it turns
    /* 0x90 */ float length;
    /* 0x94 */ float lateral_ratio_x; // cam_lateral_ratio, changed by the width of the sock
    /* 0x98 */ float lateral_ratio_y;
    /* 0x9C */ float cam_lateral_ratio;
    /* 0xA0 */ NUVEC cam_offset;
    /* 0xAC */ float cam_rail_offset;
    /* 0xB0 */ float offset_blend_x_ratio;
    /* 0xB4 */ float offset_blend_y_ratio;
    /* 0xB8 */ float offset_blend_z_ratio;
    /* 0xBC */ float cam_dist_to_target; // a fixed distance; 0: where the rail is
    /* 0xC0 */ float cam_dist_ratio; // share of the way to the target that it goes nearer
    /* 0xC4 */ float cam_1player_zoom;
    /* 0xC8 */ float cam_pullback_ratio;
    /* 0xCC */ float cam_height_above_terrain;
    /* 0xD0 */ float cam_shake;
    /* 0xD4 */ int ignore_socks[1]; // a bit for each rail that one doesn't change to from here
    /* 0xD8 */ char name[16];
    /* 0xE8 */ float cam_blend_time;
    /* 0xEC */ float burnout_threshold;
    /* 0xF0 */ float burnout_intensity;
    /* 0xF4 */ float burnout_flare;
    int ngc_fc[2];
} SOCK; // 0xF8 bytes

// all rails of a level
typedef struct SOCKSYS_s {
    /* 0x00 */ SOCK *rails;
    /* 0x04 */ int count;
} SOCKSYS; // 0x8 bytes

// a place on a rail
typedef struct SOCKSPOT_s {
    /* 0x00 */ char pad0;
    /* 0x01 */ signed char rail;
    /* 0x02 */ short frame;
    /* 0x04 */ float part;
} SOCKSPOT; // 0x8 bytes

// where something is on the socks. along counts points, ratio is the same from 0 to 1; socks has a bit for each sock
typedef struct SOCKPOSITION_s {
    /* 0x00 */ SOCKSPOT spot;
    /* 0x08 */ NUVEC position;
    /* 0x14 */ NUVEC campos;
    /* 0x20 */ SOCKANGLES angles;
    /* 0x24 */ SOCKANGLES mid_angles;
    /* 0x28 */ short next;
    /* 0x2A */ unsigned char nfound; // how many rails were near
    /* 0x2B */ char valid;
    /* 0x2C */ float along; // pieces of the rail, and a part of one
    /* 0x30 */ float ratio; // 0 to 1 of the whole rail
    /* 0x34 */ int socks;
} SOCKPOSITION; // 0x38 bytes

#endif
