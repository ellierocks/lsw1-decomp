#ifndef LSW_PAD_BUTTONS_H
#define LSW_PAD_BUTTONS_H

// The bits of the buttons of a pad in paddata and paddata_db, named after the same buttons of a DualShock 2.
// guess: the names; L3 and R3 are not seen in use
enum {
    PAD_UP = 0x1,
    PAD_DOWN = 0x2,
    PAD_LEFT = 0x4,
    PAD_RIGHT = 0x8,
    PAD_TRIANGLE = 0x10,
    PAD_CROSS = 0x20,
    PAD_SQUARE = 0x40,
    PAD_CIRCLE = 0x80,
    PAD_L1 = 0x100,
    PAD_L2 = 0x100, // one button on each side
    PAD_L3 = 0x200,
    PAD_R1 = 0x400,
    PAD_R2 = 0x400,
    PAD_R3 = 0x800,
    PAD_START = 0x4000,
    PAD_SELECT = 0x8000,
};

#define PAD_CANCEL PAD_TRIANGLE

#endif
