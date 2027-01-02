#ifndef LSW_EDFILE_H
#define LSW_EDFILE_H

/* The files of the editors (edfile.c). guess: the names of the constants. */
// where the file of the editors stands. guess: the names
enum EDFILE_MEDIA {
    EDFILE_NONE,
    EDFILE_DISC, // through nufile.c: the disc, or the computer of the developer
    EDFILE_MEMCARD
};

// what a file is opened for
enum EDFILE_MODE {
    EDFILE_READ,
    EDFILE_WRITE
};

// guess: the name; so many bytes go to the file at once
#define EDFILE_BUFFER_SIZE 0x1000

#endif
