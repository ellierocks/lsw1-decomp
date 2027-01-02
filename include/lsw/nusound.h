#ifndef LSW_NUSOUND_H
#define LSW_NUSOUND_H

// A sound of the table that the game gives. The type's name is from the Mac demo
typedef struct nusound_filename_info_s {
    char *file;
    int pitch;
    int mode;                                           // for SOUND_PlayStream
    int id;                                             // -1: the end of the table
    int end_offset;                                     // of a file .MIB; -1: any other
} nusound_filename_info_s;

#endif
