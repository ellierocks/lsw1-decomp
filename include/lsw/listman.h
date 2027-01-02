#ifndef LSW_LISTMAN_H
#define LSW_LISTMAN_H

/* Lists of a fixed number of items. Each item stands behind its LISTNODE; the caller sees only the item.
   guess: the names of the types and members; their layout is what listman.c reads and writes. */
typedef struct listnode_s {
    struct listhead_s *list;
    struct listnode_s *next;
    struct listnode_s *prev;
    union {
        short index;
        struct {
            short index;
            unsigned char used : 1;
        } bits;
    } u;
} LISTNODE;

typedef struct listhead_s {
    LISTNODE *free;
    LISTNODE *lastfree;
    LISTNODE *first;
    LISTNODE *last;
    short count;
    short itemsize;
    short nodesize;
    unsigned short nused;
    int owner; // the value of 0x0033D750 when the list was made
    int field1C;
} LISTHEAD;

#endif
