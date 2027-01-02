#ifndef LSW_NULISTTYPES_H
#define LSW_NULISTTYPES_H

/* nucore: lists. The names are those of nu2 in Wreckless. */
// what an element of a list starts with
typedef struct nulistlnk_s {
    struct nulistlnk_s *next;
    struct nulistlnk_s *prev;
} NULISTLNK;

typedef struct NULISTHDR_s {
    /* 0x00 */ void *head;
    /* 0x04 */ void *tail;
} NULISTHDR; // 0x8 bytes

#endif
