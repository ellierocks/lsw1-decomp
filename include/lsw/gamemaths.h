#ifndef LSW_GAMEMATHS_H
#define LSW_GAMEMATHS_H

// guess: the name; from 0 to 1 with a part from 0 to 1
#define SINE_OF(part) NuSinApprox((part) * 16384.0f)
// guess: the name. value goes to goal by one step; a macro, because a constant step is loaded in each branch
#define GO_TO(value, goal, step) \
    if (value > goal) { \
        value -= step; \
        if (value < goal) { \
            value = goal; \
        } \
    } else if (value < goal) { \
        value += step; \
        if (value > goal) { \
            value = goal; \
        } \
    }

#endif
