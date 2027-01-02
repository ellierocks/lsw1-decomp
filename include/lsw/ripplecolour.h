#ifndef LSW_RIPPLECOLOUR_H
#define LSW_RIPPLECOLOUR_H

/* The colour of a ring on the water: a ring and a level's effect have two each. */
// guess: the names. evidence: the three calls of AddRipple on the Xbox work out the place of each colour by itself, as
// for a union passed by value
typedef union RIPPLECOLOUR {
    unsigned char rgba[4];
    unsigned int all;
} RIPPLECOLOUR;

#endif
