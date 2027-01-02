#ifndef LSW_NURNDR_H
#define LSW_NURNDR_H

// what NuRndrClear and NuRndrGradClear clear
#define CLEAR_COLOUR 0x100
#define CLEAR_Z 0x200
#define CLEAR_DEPTH CLEAR_Z
#define CLEAR_KEEP_QUEUES 0x400
#define CLEAR_800 0x800 // nobody asks for it
#define CLEAR_ALL (CLEAR_800 | CLEAR_KEEP_QUEUES | CLEAR_COLOUR | CLEAR_DEPTH)
#define SCREEN_TARGET -1

#endif
