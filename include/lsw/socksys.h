#ifndef LSW_SOCKSYS_H
#define LSW_SOCKSYS_H

/* The rails of the cameras: a point and a direction for each of their places. */
// how SockRotationMatrix goes from one place of a sock to the next (QUATMETHOD). guess: the names
enum SOCK_ROTATION {
    SOCK_STEPS = 0,
    SOCK_BLEND_AXES = 1,
    SOCK_LERP = 2,
    SOCK_SLERP = 3,
    SOCK_CUBIC = 4,
    SOCK_HERMITE = 5
};

#define SOCK_PLACES 4 // guess: the name: so many rails at one place

#endif
