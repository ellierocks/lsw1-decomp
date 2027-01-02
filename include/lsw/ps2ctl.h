#ifndef LSW_PS2CTL_H
#define LSW_PS2CTL_H

// What the pad library gives for a pad
// evidence: Wreckless, types.h (NUPADREC): the same function there and here uses these members at the corresponding
// places
typedef struct NUPADREC {
    unsigned char ok;
    unsigned char read_id;
    unsigned char buttons_hi;
    unsigned char buttons_lo;
    unsigned char r_alg_x;
    unsigned char r_alg_y;
    unsigned char l_alg_x;
    unsigned char l_alg_y;
    unsigned char l_algpad_r;
    unsigned char l_algpad_l;
    unsigned char l_algpad_u;
    unsigned char l_algpad_d;
    unsigned char r_algpad_u;
    unsigned char r_algpad_r;
    unsigned char r_algpad_d;
    unsigned char r_algpad_l;
    unsigned char l1_alg;
    unsigned char r1_alg;
    unsigned char l2_alg;
    unsigned char r2_alg;
} NUPADREC;

// A pad
// evidence: Wreckless, types.h (nupad_s): the same function there and here sets these members at the same places
typedef struct NUPAD {
    int port;
    int slot;
    int stage;                                          // PAD_IDENTIFY ...
    int id;
    int ldx;                                            // the sticks' places: -128 .. 128, up and right are positive
    int ldy;
    int rdx;
    int rdy;
    // the same as numbers for the game, without the dead zones l_dx ...
    float l_nx;
    float l_ny;
    float l_rx;                                         // the ranges of the numbers
    float l_ry;
    float l_dx;
    float l_dy;
    float r_nx;
    float r_ny;
    float r_rx;
    float r_ry;
    float r_dx;
    float r_dy;
    unsigned char act_direct[6];
    unsigned char act_align[6];
    unsigned int paddata;                               // the buttons that are down
    unsigned int oldpaddata;
    unsigned int paddata_db;                            // that have just gone down
    unsigned int paddata_dbr;                           // that have just come up
    int analogue_sticks : 1;
    int analogue_buttons : 1;
    int valid : 1;
    int deadzone : 1;                                   // 0: the sticks are taken as they are
    // where the left and the right stick rest, x and y, as it is learned
    signed char rest[4];
    signed char rest_limit;                             // how far the place of rest can go
    signed char rest_speed;                             // how fast it goes, in 128ths of the way each frame
    NUPADREC data;
    // evidence: pcsetup_page has a pad among its variables, with 0x98 bytes
    char unknown_8D[0x0B];
} NUPAD;

#endif
