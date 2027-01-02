#ifndef LSW_NUHEAP_H
#define LSW_NUHEAP_H

// What lies in front of the bytes of a block. Behind the bytes lies a pointer to this
typedef struct NuHeapBlock_s {
    unsigned int size;                                  // of the bytes; with BLOCK_USED while the block is given away
    struct NuHeapBlock_s *next;                         // in the list of the free blocks
    struct NuHeapBlock_s *prev;
} NuHeapBlock;

#define BLOCK_USED 0x80000000
#define BLOCK_SIZE(block) ((block)->size & ~BLOCK_USED)
// What a block takes besides its bytes: the head and the pointer behind them
#define BLOCK_EXTRA 16

typedef struct NuHeap_s {
    char *start;                                        // the list starts with a block of size 0 at start + BLOCK_EXTRA
    int size;
    int blocks_used;
    int bytes_used;
} NuHeap;

#endif
