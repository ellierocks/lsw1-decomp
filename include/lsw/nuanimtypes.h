#ifndef LSW_NUANIMTYPES_H
#define LSW_NUANIMTYPES_H

/* nu3d: keys and curves of animations. */
typedef struct NUANIMKEY_s {
    /* 0x00 */ float time;
    /* 0x04 */ float dtime; // 1 / the time to the next key
    /* 0x08 */ float grad;
    /* 0x0C */ float val;
} NUANIMKEY; // 0x10 bytes

typedef struct NUANIMCURVE_s {
    /* 0x00 */ unsigned int mask; // a bit for each time that has a key
    /* 0x04 */ NUANIMKEY *animkeys;
    /* 0x08 */ unsigned int numkeys;
    /* 0x0C */ int flags;
} NUANIMCURVE; // 0x10 bytes

typedef struct NUANIMCURVESET_s {
    /* 0x00 */ int flags;
    /* 0x04 */ float *constants;
    /* 0x08 */ NUANIMCURVE **set;
    /* 0x0C */ char ncurves;
    /* 0x0D */ char padD[0x3];
} NUANIMCURVESET; // 0x10 bytes

typedef struct NUANIMDATACHUNK_s {
    /* 0x00 */ int numnodes;
    /* 0x04 */ int num_valid_animcurvesets;
    /* 0x08 */ NUANIMCURVESET **animcurvesets;
    /* 0x0C */ void *keys;
    /* 0x10 */ void *curves;
} NUANIMDATACHUNK; // 0x14 bytes

typedef struct NUANIMDATA_s {
    /* 0x00 */ float time;
    /* 0x04 */ void *node_name;
    /* 0x08 */ int nchunks;
    /* 0x0C */ NUANIMDATACHUNK **chunks;
} NUANIMDATA; // 0x10 bytes

typedef struct NUANIMTIME_s {
    /* 0x00 */ float time;
    /* 0x04 */ float time_offset;
    /* 0x08 */ int chunk;
    /* 0x0C */ unsigned int time_mask;
    /* 0x10 */ unsigned int time_byte;
    /* 0x14 */ unsigned int chunk_frame;
} NUANIMTIME; // 0x18 bytes

typedef struct NUANIMCURVEDATA_s {
    int *mask;               // a bit for each of 32 times that has a key
    unsigned short *key_ixs; // the number of keys before each 32 times
    void *key_array;
} NUANIMCURVEDATA;

// a curve: a constant, or keys (NUANIMDATA2.curveflags)
typedef union NUANIMCURVE2_u {
    float constant;
    NUANIMCURVEDATA *curvedata;
} NUANIMCURVE2;

typedef struct NUANIMDATA2_s {
    /* 0x00 */ float endframe;
    /* 0x04 */ short nnodes;
    /* 0x06 */ short ncurves;
    /* 0x08 */ short nchunks;
               short pad;
    /* 0x0C */ NUANIMCURVE2 *curves; // nnodes * ncurves of them
    /* 0x10 */ char *curveflags; // how each curve is stored: 0 is a constant
    /* 0x14 */ char *curvesetflags; // for each node: CURVE_ROTATE and the others below
} NUANIMDATA2; // 0x18 bytes

// guess: the names; the bits of curvesetflags
enum {
    CURVE_ROTATE = 1,
    CURVE_SCALE = 8,
    CURVE_COMPENSATE = 16, // the scale of the parent is taken out
    CURVE_ORIENT = 32,
    CURVE_OWN_SCALE = 64   // the scale of the root does not go to its children
};

// flags of a curve. guess: the names. CURVE_STEP: the value of the last key, without anything between two;
// CURVE_NEAREST: of the key that is nearer
enum { CURVE_STEP = 1, CURVE_NEAREST = 2 };

// the order of the curves of a bone
// evidence: Wreckless, types.h: nuanimcomponents_e
enum {
    NUANIM_X_TRANSLATION, NUANIM_Y_TRANSLATION, NUANIM_Z_TRANSLATION,
    NUANIM_X_ROTATION, NUANIM_Y_ROTATION, NUANIM_Z_ROTATION,
    NUANIM_X_SCALE, NUANIM_Y_SCALE, NUANIM_Z_SCALE,
    NUANIM_NUMMTXOPERATIONS
};

#endif
