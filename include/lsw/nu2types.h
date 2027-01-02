#ifndef LSW_NU2TYPES_H
#define LSW_NU2TYPES_H

/* Shared nu2 types. See config/nu2-types.tsv for the uses that identify them. */
// a function without arguments, and one that prints a message
typedef void VoidFunction(void);

typedef void ErrorFunction(char *, ...);

typedef struct NUVEC_s {
    float x;
    float y;
    float z;
} NUVEC;

typedef struct NUVEC4_s {
    float x;
    float y;
    float z;
    float w;
} NUVEC4;

typedef struct NUQUAT_s {
    float x;
    float y;
    float z;
    float w;
} NUQUAT;

typedef struct NUPLANE_s {
    float a;
    float b;
    float c;
    float d;
} NUPLANE;

typedef union {
    struct {
        float _00, _01, _02, _03;
        float _10, _11, _12, _13;
        float _20, _21, _22, _23;
        float _30, _31, _32, _33;
    };
    // guess: names for indexed access to the same matrix
    float m[4][4];
    float v[16];
} NUMTX;

/* guess: the names, and that they were types: matrices and places for which the Xbox version turns the stack. NUMTX16:
   a matrix of a function that draws
   (DrawStarField, DrawZipUps). NUMTX32: KillParts, CUT_DrawCharacter, CUT_EvalCharacter, edrtlDrawCircle
  , edrtlDrawSquare. NUVEC16: the point that TerrainSkin returns, and SpaceRumbleProcess. */
typedef NUMTX NUMTX16;

// guess: the name
typedef struct {
    float r;
    float g;
    float b;
    float a;
} NUCOLOUR4F;

#endif
