#ifndef LSW_NUFILE_H
#define LSW_NUFILE_H

// A NUFILE says what it is by its size: from 1 on a file of a device (its descriptor plus 1), from 0x400 on one in
// memory, from 0x800 on one in a pack,
// from 0x1000 on one on a memory card. 0 is no file. guess: the names; the values are the borders in NuFileOpenSize
typedef int NUFILE;

#define NUFILE_MEM_BASE 0x400
#define NUFILE_DAT_BASE 0x800
#define NUFILE_CARD_BASE 0x1000
// guess: from this descriptor on, the sound library reads the file (nusound.c)
#define FIRST_SOUND_FILE 17
#define NUFILE_MAXDEVICES 16                            // evidence: a message in NuFileAddDevice
#define NUDAT_MAX_FILES 20
#define NUFILE_BUFFER_SIZE 0x400
#define NUFILE_PATH_SIZE 0x100
#define DISC_VERSION ";1"                               // every name on a disc ends in it

struct NuFileInfo_s;

// What was last read of a file. The four go from file to file: the next one gets the buffer that was handed out first
typedef struct NuFileBuffer_s {
    struct NuFileInfo_s *owner;
    int time;                                           // file_time_count when the owner got it
    char data[NUFILE_BUFFER_SIZE];
} NuFileBuffer;

// An open file of a device, by its descriptor
typedef struct NuFileInfo_s {
    int fd;
    int pos;                                            // where the game reads next
    int device_pos;                                     // where the device stands
    int size;
    int buffer_start;                                   // the part of the file that the buffer holds
    int buffer_size;
    int buffered;
    // its first sector on the disc, if that is asked for (nufile_lsn_allowed)
    int lsn;
    int mode;                                           // NUFILEMODE
    NuFileBuffer *buffer;
} NuFileInfo;

// A file or a folder of a pack. childix: above 0 the first thing in the folder, else the number of the file with a
// minus
typedef struct NUDFNODE_s {
    short childix;
    short sibix;                                        // the next one in the same folder, 0: the last
    char *txt;
} NUDFNODE;

// Where a file of a pack is, and how large
typedef struct NUDATFINFO_s {
    int foffset;
    int flen;                                           // in the pack
    int uplen;                                          // unpacked
    int ppack : 1;                                      // packed (rnc.c)
} NUDATFINFO;

// A pack (.dat) that is open: many files in one. Its table of contents is in memory behind this
typedef struct NUDATHDR_s {
    int ver;
    int nfiles;
    NUDATFINFO *finfo;
    int treecnt;
    NUDFNODE *filetree;                                 // the names; the first is the root
    int leafnamesize;
    char *leafnames;
    int dfhandle;                                       // the file of it that is open: there can only be one
    NUFILE fh;                                          // the pack itself
    short intalloc;                                     // 1: allocated by NuDatOpenEx
    short openmode;                                     // NUFILEMODE
    int start_lsn;                                      // its first sector on the disc
    char *path;
    int fhpos;                                          // where fh stands
} NUDATHDR;

// An open file of a pack. Places are counted from the start of the pack
typedef struct NuDatFile_s {
    NUDATHDR *dat;
    int foffset;
    int pos;
    int flen;
    int uplen;
    int field14;
    int used;
    int ppack : 1;
} NuDatFile;

enum NuFileDeviceType {
    DEVICE_HOST = 0,                                    // the computer that the console is connected to
    DEVICE_CARD = 1,
    DEVICE_DISC = 2,
    // only for NuFileInitEx and NuFileGetDevice
    DEVICE_DVD = -1,
    DEVICE_CD = -2,
    DEVICE_DEFAULT = -3
};

// Something that has files, with a name that ends in a colon
typedef struct nufile_device_s {
    int type;                                           // NuFileDeviceType
    int number;                                         // among those of its type
    int flags;
    int status;                                         // from interrogate
    char separator;                                     // between folders
    // guess: 8 and 3 for the disc, 32 for a card: how long names may be
    int max_name;
    int max_extension;
    int max_files;                                      // guess: 40 for the disc, 18 for a card: files in a folder
    int free_space;
    int port;                                           // of a memory card; the disc has DEVICE_CD or DEVICE_DVD here
    int slot;
    int field2C[2];
    char name[0x10];
    int match_length;                                   // so many letters of the name decide
    int name_length;                                    // with the colon
    char root[0x10];                                    // the name for the system, "cdrom0:\"
    char description[0x40];
    char working_dir[0x80];
    char system_dir[0x80];                              // where the modules of the IOP are
    char dll_dir[0x80];                                 // guess: the third folder that Wreckless has
    int (*format_name)(struct nufile_device_s *device, char *out, char *name, int size); // makes a whole path of a name
    int (*interrogate)(struct nufile_device_s *device); // is it there? The new status
} NUFILE_DEVICE;

#endif
