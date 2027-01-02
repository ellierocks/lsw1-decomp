#ifndef LSW_TEXT3D_H
#define LSW_TEXT3D_H

/* Text on the screen and in the level. */
// how a text stands to its place; without one of them it is in the middle. guess: the names
enum {
    TEXT_TOP = 1, // the place is at its top
    TEXT_LEFT = 2,
    TEXT_BOTTOM = 4,
    TEXT_RIGHT = 8,
};

// the box round a text
typedef struct {
    char pad0[4];
    float x;
    float y;
    char padC[4];
    float width;
    float height; // below the first line, so less than 0
} MESSAGEBOX;

#endif
