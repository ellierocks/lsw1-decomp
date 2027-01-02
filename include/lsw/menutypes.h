#ifndef LSW_MENUTYPES_H
#define LSW_MENUTYPES_H

/* gameapi: the menus of the game. */
// how far a menu is moved from its place
typedef struct MENUSHIFT_s {
    /* 0x00 */ float x;
    /* 0x04 */ float y;
} MENUSHIFT; // 0x8 bytes

// up to right_held, start to r1: the buttons as this frame has them
typedef struct MENU_s {
    /* 0x00 */ float time;
    /* 0x04 */ float time_on_line;
    /* 0x08 */ short x;
    /* 0x0A */ short y;
    /* 0x0C */ short min_x; // what x can be
    /* 0x0E */ short min_y;
    /* 0x10 */ short max_x;
    /* 0x12 */ short max_y;
    /* 0x14 */ short kind; // MENU_
    /* 0x16 */ signed char last_kind;
    /* 0x17 */ signed char next_kind; // menu that follows after change_time; -1: none
    /* 0x18 */ float change_timer; // runs up to change_time
    /* 0x1C */ float change_time;
    /* 0x20 */ float up_time; // until up counts again while it is held
    /* 0x24 */ float down_time;
    /* 0x28 */ float left_time;
    /* 0x2C */ float right_time;
    // guess: how often a button that is held has counted again; 0 once it is let go, and nothing else touches these
    // four
    /* 0x30 */ signed char up_repeats;
    /* 0x31 */ signed char down_repeats;
    /* 0x32 */ signed char left_repeats;
    /* 0x33 */ signed char right_repeats;
    /* 0x34 */ int now_y; // the chosen line in what is drawn
    /* 0x38 */ int now_x;
    /* 0x3C */ int old;
    /* 0x40 */ int held;
    /* 0x44 */ int pressed;
    /* 0x48 */ int width;
    /* 0x4C */ int height;
    /* 0x50 */ int sound; // to play in this frame
    /* 0x54 */ int two_players; // guess: the name; both play: the one who pauses can leave the game
    /* 0x58 */ int up;
    /* 0x5C */ int down;
    /* 0x60 */ int left;
    /* 0x64 */ int right;
    /* 0x68 */ int accept;
    /* 0x6C */ int cancel;
    /* 0x70 */ int up_held;
    /* 0x74 */ int down_held;
    /* 0x78 */ int left_held;
    /* 0x7C */ int right_held;
    /* 0x80 */ int start;
    /* 0x84 */ int select;
    /* 0x88 */ int l1;
    /* 0x8C */ int r1;
    /* 0x90 */ unsigned int line; // the line that is drawn now
    /* 0x94 */ float entry_scale; // how large the entries are: for dme_sy and dme_sx
    /* 0x98 */ float draw_x;
    /* 0x9C */ float draw_y;
    /* 0xA0 */ float draw_z;
    /* 0xA4 */ float indent; // guess: how far each entry stands to the right of the last
    /* 0xA8 */ float top;
    /* 0xAC */ char padAC[0x4];
    /* 0xB0 */ int paused;
    /* 0xB4 */ int unused_b4; // these five are set when a menu opens over another one or closes, and nothing reads them
    /* 0xB8 */ int unused_b8;
    /* 0xBC */ int unused_bc;
    /* 0xC0 */ int unused_c0;
    /* 0xC4 */ int unused_c4;
    /* 0xC8 */ MENUSHIFT *shift; // moves single lines
    /* 0xCC */ float shift_scale; // how far
    /* 0xD0 */ char padD0[0x4];
    /* 0xD4 */ float scale;
    /* 0xD8 */ float line_height;
    /* 0xDC */ int no_up_down; // guess: the name; the cursor does not go up or down; nothing sets it
} MENU; // 0xE0 bytes

#endif
