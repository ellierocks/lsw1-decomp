#ifndef LSW_TERRAINTYPES_H
#define LSW_TERRAINTYPES_H

#include "lsw/nu2types.h"

// a face of the ground, of one or two triangles: v[0], v[1], v[2] and v[3], v[2], v[1]
typedef struct {
    float min_x, max_x, min_y, max_y, min_z, max_z;
    NUVEC v[4];
    NUVEC norm[2]; // norm[1].y is NO_SECOND_TRIANGLE when there is only one triangle
    unsigned char surface;
    unsigned char extra;  // bits: only a search with one of them finds it; 0: every search
    unsigned char scan_flags; // guess: the name; TERR_OPTIONAL, TERR_CRUSH
    unsigned char wall_flags; // guess: the name; TERR_WALL_..., TERR_KIND_...
} TERTYPE;

// guess: the name; the height of the second normal of a face that is only one triangle
#define NO_SECOND_TRIANGLE 65536.0f
#define TERR_WALL_SLOPE 0.707f // guess: the name; a face whose normal has less in y is a wall: steeper than 45 degrees
// The height that NewShadow gives where there is no ground, and every other height that is not there
#define NO_GROUND 2000000.0f
// how many there are at most. guess: the names
#define TERR_SCAN_SLOTS 512          // of a search
#define TERR_TRACKS 64
#define TERR_CACHES 16
#define TERR_ACTIVE_PLATS 96
#define TERR_BOX_POINTS 16           // corners of a wall that have one box
#define TERR_NO_BOX 2147483648.0f    // in the y of the first of them: fewer than 16 are left
// TERSEARCH.scan_mode. guess: the names
#define TERR_SCAN_BALL 0
#define TERR_SCAN_RAY 1
// TERTYPE.scan_flags
#define TERR_OPTIONAL 0x40 // guess: the name; a search can leave these out
#define TERR_CRUSH 0x80 // guess: surface is how it crushes what is inside of it: PlatCrush
#define TERR_KIND_MASK 0x7C  // from an extra byte of 240 and more in the file: 240 is 4, 241 is 8 ...
#define TERR_KIND_ALWAYS_WALL 0x4 // guess: the name; nothing stands on it, it pushes away

// The faces that a search looks at, for each piece of terrain: first a slot with how many and the piece, then as many
// slots with a face. The last one has the count 0; a count below 0 means that the piece is left out for now.
typedef union {
    TERTYPE *poly;
    struct {
        short count;
        short item_idx;
    } hdr;
} TERSCANSLOT;

// TERSEARCH.hit_type
enum {
    TERR_HIT_NONE = 0,
    TERR_HIT_FACE = 1,
    TERR_HIT_EDGE = 2,
    TERR_HIT_CORNER = 3,
    TERR_HIT_SPHERE = 4,
    TERR_HIT_KIND = 0xF,    // the bits of those above
    TERR_HIT_INSIDE = 0x10, // added to the others: it was already too near when the move began
};

// terrhitflags: what a movement has touched. guess: the names
enum {
    TERR_TOUCH_WALL = 1,
    TERR_TOUCH_GROUND = 2,
    TERR_TOUCH_SPHERE = 4,
    TERR_TOUCH_WALL_FIXED = 0x10, // a wall that is not of a platform
};

// shadhit and eshadhit: where NewCast found the ground. guess: the names
enum {
    TERR_FOUND_UNKNOWN = 0,
    TERR_FOUND_ABOVE = 1, // a little over the place
    TERR_FOUND_BELOW = 2,
    TERR_FOUND_NONE = 3,
};

// what a search needs while it runs. It is on the scratchpad
typedef struct {
    unsigned int was_inside : 1; // guess: the name; the hit before this one was inside of something, see inside_norm
    NUVEC start_pos;
    NUVEC start_move;
    NUVEC pos; // what is left of them
    NUVEC move;
    unsigned char scan_mode; // TERR_SCAN_
    unsigned char wall_hit;  // the face that was hit is a wall
    short mover_index;       // guess: which creature moves, by the call in creature.c; -1: none
    float min_move;          // a shorter move is none
    float move_xz_len;       // the length of the move, seen from above
    unsigned char *track_id; // the id of a TERTRACK
    float rot_x;             // the direction as two angles
    float rot_y;
    float move_len;
    float y_offset;          // the radius
    float radius_sqr;
    float inv_radius;
    float sphere_y_off_scale; // the scale in y
    float sphere_y_scale_sqr;
    float sphere_y_scale;
    float inv_sphere_y_scale_sqr;
    short hit_item;          // the piece that was hit, or -1
    char pad6A[0x2];
    NUVEC rel_pos;           // where the move begins and ends, from the origin of the piece
    NUVEC rel_end;
    unsigned char hit_type;  // TERR_HIT_...
    unsigned char hit_edge;  // TERR_EDGE_
    short unused86;
    TERSCANSLOT *plat_scan_start; // the platforms in scan_buf
    TERTYPE *hit_poly;
    TERTYPE *test_poly;
    float hit_time;          // when it is hit, from 0 to 1
    float unclamped_hit_time; // the same, may be less than 0
    float hit_time_bias;
    float plane_bias;
    NUVEC hit_norm;          // the normal there
    NUVEC world_norm;
    NUVEC plat_pos;
    NUVEC plat_norm;
    NUVEC inside_norm;       // guess: the name; the normal of the last hit that was inside
    char padE4[0x18];
    NUVEC rot_v[4];          // the corners of a face, turned so that the move goes along z
    char pad128[0x1C];
    TERSCANSLOT scan_buf[TERR_SCAN_SLOTS];
} TERSEARCH;

// TERRSITU.type
enum {
    TERR_OFF = -1,
    TERR_GROUND = 0,
    TERR_PLATFORM = 1,
};

// what the file says of a piece
typedef struct {
    unsigned int rotates : 1; // of a platform
    unsigned int unused1 : 31;
} TERRFLAGS;

// a piece of the terrain
typedef struct {
    NUVEC pos;
    short *data;   // TERGROUPs with their faces
    NUVEC min;     // the box around it
    NUVEC max;
    TERRFLAGS flags;
    int type;      // TERR_OFF, TERR_GROUND, TERR_PLATFORM
    short inst_id; // the platform that it belongs to
    short id;
    float radius;  // for a platform that rotates
} TERRSITU;

// some faces of a piece. The faces follow it, then the next group; num_polys below 0 ends them
typedef struct {
    short id;
    short num_polys;
    float min_x, max_x, min_z, max_z;
} TERGROUP;

// a platform
typedef struct {
    NUMTX old_mtx;           // where it was before
    NUMTX *mtx;              // where it is; 0: there is none
    void *callback;          // called when something stands on it
    short terr_idx;          // its piece of the terrain
    short inst_id;           // the instance of the scene
    unsigned int rotates : 1;
    unsigned int stood_on : 1;
    unsigned int : 30;
    short bounce_cnt;        // for how many frames it bounces
    char pad52[0x2];
    float bounce_gravity;    // the speed that is added while something stands on it; 0: it does not bounce
    float bounce_y;          // how far it is from its place
    float bounce_speed;
    float bounce_tension;
    float bounce_damping;
    unsigned int *inst_flags; // of the instance: NUINSTANCE_VISIBLE; 0: it is always there
} TERPLATFORM;

// what stands on a platform or slides along a wall
typedef struct {
    void *id;        // 0: free
    short plat_idx;  // the platform
    short flags; // TERTRACK_ON_PLATFORM
    short plat_time; // guess: the name; for how many frames it still counts as on the platform
    short wall_time; // guess: the name; the same for the wall
    NUVEC wall_norm;
} TERTRACK;

#define TERTRACK_ON_PLATFORM 0x1 // guess: the name

// the faces around a place, kept from an earlier search
typedef struct {
    NUVEC pos;
    char padC[0xC];
    short age;       // for how many frames it is still good
    char pad1A[0x2];
    TERSCANSLOT polys[TERR_SCAN_SLOTS];
} TERCACHE;

// a wall from the file: a line of corners. Every 16 of them (TERR_BOX_POINTS) begin with the box around the 16 in the y
// of the first 4.
// The word before it is the address of the next one
typedef struct {
    unsigned short count; // how many corners
    unsigned char surface;
    unsigned char extra;  // as in a TERTYPE
    NUVEC pts[1];
} TERWALLSPLINE;

// a corner of a wall; two of them make a wall
typedef struct {
    NUVEC pos;
    unsigned char surface;
    unsigned char extra;
    unsigned char scan_flags;
    unsigned char wall_flags;
} TERWALLPOINT;

// a part of the ground, seen from above
typedef struct {
    short start; // where its pieces begin in grid_indices
    short count;
    float min_x, min_z, max_x, max_z;
} TERCELL;

#define PLATFORM_CELL 256 // the cell with all platforms

// the ground of a level: its pieces, its platforms, and the grid to find them
typedef struct {
    TERRSITU *items;
    char pad4[0x60];
    int unused64;
    TERPLATFORM *platforms;
    short active_plats[TERR_ACTIVE_PLATS]; // the pieces near the camera
    int num_active_plats;
    NUVEC cam_min;          // the box around what the camera sees
    NUVEC cam_max; // of the part that is near the camera
    TERWALLSPLINE *wall_splines;
    short num_terr;         // how many pieces
    short version;          // 0: compute which faces can be walked on
    int num_grid_entries;
    int num_del_plats;      // how many platforms were made for one frame
    short del_plat_ids[32];
    TERTRACK tracks[TERR_TRACKS];
    TERCELL cells[PLATFORM_CELL + 1];
    int min_y;
    int num_cells;          // without PLATFORM_CELL
    short *grid_indices;
    TERCACHE cache[TERR_CACHES + 1]; // the last one is not used
    int maxterlist;         // the most that num_grid_entries can be
    int maxter;             // and num_terr
    int maxplat;            // and how many platforms
} TERRSET;

// how a platform bends between two ends
typedef struct {
    NUMTX mtx;
    NUVEC scale; // guess: how much it swells in between
    float unused4_c;
    NUVEC translation;
} TERSKINEND;

// a platform that bends
typedef struct {
    NUMTX *start;
    TERSKINEND *end;
    NUVEC4 (*samples)[11]; // the matrices, computed before; 0: there are none
    float length;
    short *data;
    short item_idx;        // the piece
    short slot;            // its place in SkinMemInfo
    short mode;
    short flip;            // the order of the corners
} PLATSKININFO;

// a place in memory for the bent corners of a platform
typedef struct {
    int time;  // when it was used last
    short skin; // the PLATSKININFO that is in it; -1: nothing
    char pad6[0x2];
} SKINMEMINFO;

// a line that a point moves along
typedef struct {
    NUVEC dir;
    float length;
    NUVEC start;
    float unused1_c; // evidence: the place on the stack that the Xbox version leaves for it
} TERLINE;

// a function that the terrain calls at the beginning of a frame
typedef struct {
    void (*func)(void *);
    void *arg;
} TERPLATCALLBACK;

// where something was hit
typedef struct {
    NUVEC pos;
    NUVEC norm;
    union {
        unsigned char surface[4]; // the four bytes of a TERTYPE
        signed char kind; // the first of them
        int all;
    };
} TERIMPACTDATA;

// a ball of the thing that moves, for its test against the ground
typedef struct {
    NUVEC pos;
    float radius;
} TERSPHERE;

#endif
