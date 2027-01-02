#ifndef LSW_NUANIM_H
#define LSW_NUANIM_H

// how the keys of a curve are stored
// evidence: Wreckless, types.h: NUANIMKEYTYPES_e. guess: NUANIMKEYTYPE_LONG and NUANIMKEYTYPE_SCALED with their types,
// which Wreckless doesn't have
typedef enum NUANIMKEYTYPES_e {
    NUANIMKEYTYPE_NONE,    // no keys: a constant
    NUANIMKEYTYPE_BIG,     // NUANIMKEYBIG
    NUANIMKEYTYPE_SMALL,   // NuSmallKeyArray
    NUANIMKEYTYPE_INTEGER, // NUANIMKEYINTEGER
    NUANIMKEYTYPE_BOOLEAN, // only the bits of the mask
    NUANIMKEYTYPE_LONG,    // NuLongKeyArray
    NUANIMKEYTYPE_SCALED   // NuScaledKeyArray
} NUANIMKEYTYPES;

typedef struct NUANIMKEYBIG_s {
    float time;
    float dtime; // 1 / the time to the next key
    float val;
    float grad;  // how fast the value changes here
} NUANIMKEYBIG;

// keys with small numbers; the array that they stand in has the units
typedef struct NUANIMKEYSMALL_s {
    short val;
    char grad;
    unsigned char time;
} NUANIMKEYSMALL;

typedef struct NUANIMKEYLONG_s {
    short val;
    char grad;
    unsigned short time;
} NUANIMKEYLONG;

typedef struct NUANIMKEYINTEGER_s {
    float val;
    float time;
} NUANIMKEYINTEGER;

typedef struct NuSmallKeyArray_s {
    float gradient; // the unit of grad
    float value;    // the unit of val
    NUANIMKEYSMALL keys[1];
} NuSmallKeyArray;

typedef struct NuLongKeyArray_s {
    float gradient;
    float value;
    float offset;   // is added to every val
    NUANIMKEYLONG keys[1];
} NuLongKeyArray;

typedef struct NuScaledKeyArray_s {
    float gradient;
    float value;
    float offset;
    float scale; // the unit of time
    NUANIMKEYSMALL keys[1];
} NuScaledKeyArray;

// flags of NUJOINTDATA and of NUJOINTANIM. guess: the names
enum { BONE_LOCATOR = 8 };

enum { ADD_ROTATION = 1, ADD_POSITION = 2, ADD_SCALE = 4, LIMIT_X = 8, LIMIT_Y = 16, LIMIT_Z = 32 };

// angles of 0x10000 steps
typedef struct NUIVEC_s {
    int x;
    int y;
    int z;
} NUIVEC;

#endif
