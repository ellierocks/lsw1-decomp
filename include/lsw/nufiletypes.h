#ifndef LSW_NUFILETYPES_H
#define LSW_NUFILETYPES_H

/* How a file is opened, where a place in it is counted from, and whether reading is done (nufile.h). */
typedef enum nufilemode_e {
    NUFILE_READ, NUFILE_WRITE, NUFILE_APPEND, NUFILE_READ_NOWAIT, NUFILE_MODE_CNT
} NUFILEMODE;

typedef enum nufileseek_e {
    NUFILE_SEEK_START, NUFILE_SEEK_CURRENT, NUFILE_SEEK_END, NUFILE_SEEK_CNT
} NUFILESEEK;

#endif
