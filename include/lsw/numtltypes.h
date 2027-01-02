#ifndef LSW_NUMTLTYPES_H
#define LSW_NUMTLTYPES_H

#include "lsw/nu2compiler.h"
#include "lsw/nu2types.h"
#include "lsw/gsframe.h"

// where a texture stands: two shifts, and the same as whole numbers of 12 bits
typedef struct UVOFFSET_s {
    float u;
    float v;
    char pad8[0x1C];
    int fixed_u;
    int fixed_v;
} UVOFFSET;

typedef struct NUMTL_s NUMTL;

// an address in a buffer that is given out piece by piece: each kind of data moves it on by its own size.
// The symbols of the Mac demo name the type in the parameters of NuGScnRead, NuTexAnimProgReadScript and many others.
// That it is a union shows in the code: a store through one of its members may change any other object in memory, so
// the
// compiler keeps loads behind it.
typedef union variptr_t {
    char *bytes;
    short *shorts;
    unsigned short *ushorts;
    int *words;
    unsigned int *colours;
    uint64 *longs;
    float *floats;
    NuGsFrame *frames;
    NuGsTest *tests;
    GIFTAG *giftags;
    NUMTX *matrices;
    struct DMATAG_s *tags;
    UVOFFSET *place;
    unsigned int address;
    void *any;
} variptr_t;

// a stream of commands for the renderer, 0x38 bytes
typedef struct {
    char *base;
    variptr_t ptr;
    void *t_base;
    void *t_ptr;
    int gs_ptr;
    NUMTL *mtl; // the material that the stream belongs to
    void *mpg; // the program of VU1 that it uses
    unsigned int drawpri; // its place in the order
    int local_mtx_id;
    short view_mtx_id;
    short scissor_id;
    short xyoffset_id;
    short fx_mtx_id;
    variptr_t misc_addr; // the block of lights or matrices that it uses
    unsigned int attr;
    int tid;
} RNDRSTREAM;

// a colour without an alpha, from 0 to 1
typedef struct {
    float r, g, b;
} NUCOLOUR3;

typedef struct {
    unsigned char alpha;
    unsigned char filter;
    unsigned char fx;
    unsigned char utc;
    unsigned char vtc;
    unsigned char cull;
    unsigned char zmode;
    unsigned char lighting;
    unsigned char colour;
    unsigned char fill;
    unsigned char atst;
    unsigned char aref;
    unsigned char afail;
    unsigned char uvmode;
    unsigned char ot;
    unsigned char shade;
    unsigned char date;
    unsigned char datm;
    unsigned char track_mtx;
    unsigned char flat2d;
} NUMTLATTRIB;

// evidence: Wreckless: the names and values of PS2_CULLMODE_... and PS2_ZMODE_... are in its debug info, and those of
// the members above.
// guess: all other names; the values are those that NuMtlUpdateEx and CreateStateBlock tell apart
enum { PS2_CULLMODE_NONE = 0, PS2_CULLMODE_CW = 1, PS2_CULLMODE_CCW = 2 };

// compare depths and write them; only compare; only write; neither
enum { PS2_ZMODE_CMPUPD = 0, PS2_ZMODE_CMP = 1, PS2_ZMODE_UPD = 2, PS2_ZMODE_DISABLED = 3 };

// MIP: blends between the levels of the texture
enum { MTL_FILTER_NEAREST = 0, MTL_FILTER_LINEAR = 1, MTL_FILTER_MIP = 2 };

enum { MTL_LIT = 0, MTL_XFORMUV = 1, MTL_UNLIT = 2, MTL_TRICA = 3 };

enum { MTL_WRAP = 0, MTL_CLAMP = 1 };

// how a pixel is mixed with the picture: src is the material, dst the picture; each is weighted with an alpha
enum {
    MTL_ALPHA_NONE = 0,
    MTL_ALPHA_BLEND = 1,     // src * src alpha + dst * (1 - src alpha)
    MTL_ALPHA_ADD = 2,       // src * src alpha + dst
    MTL_ALPHA_SUB = 3,       // dst - src * src alpha
    MTL_ALPHA_ADD_DST = 4,   // dst * src alpha + dst
    MTL_ALPHA_FADE_DST = 5,  // dst - dst * src alpha
    MTL_ALPHA_SCALE_DST = 6, // dst * src alpha
    MTL_ALPHA_SCALE_SRC = 7, // src * src alpha
    MTL_ALPHA_COPY_SRC = 8,  // src
    MTL_ALPHA_DST_ALPHA = 9  // src * dst alpha + dst * (1 - dst alpha)
};

// what happens to a pixel that fails the alpha test: nothing is written, only the colour, only the depth, only red,
// green and blue
enum { MTL_FAIL_KEEP = 0, MTL_FAIL_FRAME = 1, MTL_FAIL_DEPTH = 2, MTL_FAIL_RGB = 3 };

#define MTL_OPAQUE 0.999f
#define MTL_TEST_ALWAYS 1

// fxid. guess: the names, from the programs of VU1 and the callbacks that they choose
enum {
    NU_MTL_FX_MATRIX = 0x10, // a flag: takes the matrix of the effects
    NU_MTL_FX_HIGHLIGHT = 0x20,
    NU_MTL_FX_DEFAULT = 0x80,
    NU_MTL_FX_GLASS = 0x82,
    NU_MTL_FX_ENVIRONMENT = 0x83,
    NU_MTL_FX_WATER_SCREEN = 0x84,
    NU_MTL_FX_WATER = 0x85,
    NU_MTL_FX_WATER_UV = 0x86,
    NU_MTL_FX_NORMAL = 0x8A,
    NU_MTL_FX_UV_SCALE = 0x8B,
    NU_MTL_FX_PATCH_SPHERE = 0x8C,
    NU_MTL_FX_NORMAL_FIXED = 0x8D,
    NU_MTL_FX_WATER_UV_2 = 0x8E,
    NU_MTL_FX_TRICU = 0x8F,
    NU_MTL_FX_GLASS_COPY = 0x97 // the glass of the GameCube, which takes a copy of the picture
};

// a material: 0x11C bytes (NuMtlCreateEx)
struct NUMTL_s {
    /* 0x00 */ char state_block[0xA4]; // what the renderer keeps of it
    /* 0xA4 */ short accesscount;
    /* 0xA6 */ short used : 1;
    short fromblock : 1;
    short intalloc : 1;
    short zupd : 1;
    short built : 1;
    short loading : 1;
    short pad_a6 : 2;
    short renderplane_id : 8; // the number of its render plane
    /* 0xA8 */ char padA8[0x4];
    /* 0xAC */ NUMTL *snext; // next of its render plane
    /* 0xB0 */ NUMTL *slast; // previous of its render plane
    union {
        /* 0xB4 */ NUMTL *next;
        unsigned int next_id; // the one-based index in a scene file, before it is linked
    };
    /* 0xB8 */ NUMTLATTRIB attrib;
    /* 0xCC */ struct NUDISPLAYMTL_s *dmtl;
    /* 0xD0 */ NUCOLOUR3 diffuse;
    /* 0xDC */ float fx1;
    /* 0xE0 */ float fx2;
    /* 0xE4 */ float fx3;
    /* 0xE8 */ float fx4;
    /* 0xEC */ char padEC[0x4];
    /* 0xF0 */ float alpha;
    /* 0xF4 */ int tid; // the number of its texture
    /* 0xF8 */ short sort_pri;
    /* 0xFA */ unsigned char L;
    /* 0xFB */ unsigned char uanmmode : 4; // MTL_UV_...
    unsigned char vanmmode : 4;
    /* 0xFC */ float du;
    /* 0x100 */ float dv;
    /* 0x104 */ float su;
    /* 0x108 */ float sv;
    /* 0x10C */ void (*callback)(NUMTL *mtl, RNDRSTREAM *stream, int step);
    /* 0x110 */ char context;
    /* 0x111 */ unsigned char fxid;
    /* 0x112 */ unsigned char special_id;
    /* 0x113 */ unsigned char anim_listed;
    /* 0x114 */ int fb_mask;
    /* 0x118 */ char pad118[0x4];
};

#endif
