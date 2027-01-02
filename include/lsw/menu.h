#ifndef LSW_MENU_H
#define LSW_MENU_H

// Whether an extra can be used. Each compiler needs its own of the two forms for the original's bytes.
#define HAS_EXTRA(number) (Game.extras >> (number) & 1)

#endif
