#ifndef LSW_NUFILEPAK_H
#define LSW_NUFILEPAK_H

#define FILEPAK_MAX_ALIGN 0x800                         // evidence: a message in NuFilePakLoad
// The version, and the first thing in the file. guess: the names
#define FILEPAK_PLAIN 0x12345678
#define FILEPAK_WITH_SUM 0x12345679
#define FILEPAK_WITH_KEY 0x1234567A                     // only Windows reads it
#define FILEPAK_ENCRYPTED 1
#define FILEPAK_KEYS

// guess: the names; the values of fpk_err, by what is wrong where they are set
enum NuFilePakError {
    FPK_OK = 0,
    FPK_ERROR_LOAD = 1,
    FPK_ERROR_CHECKSUM = 3,
    FPK_ERROR_VERSION = 4,
    FPK_ERROR_SIZE = 5,                                 // also an alignment that is too large
    FPK_ERROR_KEY = 6                                   // an encrypted pack and no key, or the wrong one
};

// A file of it. Its name and its bytes are counted from the first byte of the pack
typedef struct NuFilePakItem_s {
    int name_offset;
    int data_offset;
    int size;
    int align;
    unsigned int keep : 1;                              // guess: the names. The GameCube version marks what it needs,
    unsigned int dropped : 1;                           // gives back the rest and counts it as not there
    int field14;
    int field18;
} NuFilePakItem;

typedef struct NuFilePak_s {
    unsigned int version;
    unsigned int num_items;
    int size;
    union {
        NuFilePakItem plain[1];
        struct {
            int checksum;                               // of all bytes, counted while this is 0
            // guess: the name. The next version of the format, on the GameCube, has them here
            int flags;
            NuFilePakItem items[1];
        } sum;
        struct {
            int checksum;
            int flags;                                  // FILEPAK_ENCRYPTED
            int plain_checksum;                         // as checksum, of the pack before it was encrypted
            NuFilePakItem items[1];
        } key;
    } body;
} NuFilePak;

#endif
