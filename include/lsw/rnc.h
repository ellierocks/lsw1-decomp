#ifndef LSW_RNC_H
#define LSW_RNC_H

/* Files that are packed with RNC (rnc.c). NuPPLoadBuffer is from the messages; guess: NuPPUnpack, NuPPHeader,
   NuPPStack. */
// "RNC" and the method 2, as the bytes are in the file
#define PACKED_FILE 0x02434E52
#define PACKED_HEADER_SIZE 18

// The start of a packed file. The two sizes have their highest byte first
typedef struct NuPPHeader_s {
    unsigned int magic;
    unsigned int unpacked;
    unsigned int packed;
} NuPPHeader;

#define SWAP_BYTES(value) \
    (((value) >> 24) | (((value) & 0xFF0000) >> 8) | (((value) & 0xFF00) << 8) | ((value) << 24))

#endif
