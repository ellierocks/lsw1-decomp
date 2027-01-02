#ifndef LSW_APIDEBRISTYPES_H
#define LSW_APIDEBRISTYPES_H

/* gameapi: the debris effects that the game uses by their number. */
// guess: the name; one of the effects
typedef struct PARTDEBEFFECT_s {
    /* 0x00 */ int id;
    /* 0x04 */ char name[0x10]; // guess: the name
} PARTDEBEFFECT; // 0x14 bytes

// guess: the names of the members
typedef struct APIDEBRISSYS_s {
    /* 0x00 */ int first;
    /* 0x04 */ int count;
    /* 0x08 */ PARTDEBEFFECT *effects;
} APIDEBRISSYS; // 0xC bytes

#endif
