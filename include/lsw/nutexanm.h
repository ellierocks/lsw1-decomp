#ifndef LSW_NUTEXANM_H
#define LSW_NUTEXANM_H

#define NTA_SIGNALS 32
#define NTA_STACK 16      // calls, and loops, inside each other

// the instructions of a program: the array is as long as the program
// guess: a structure of its own: NuTexAnimEnvProc adds each index to its address
typedef struct NuTexAnimCode_s {
    short words[1];
} NuTexAnimCode;

// a program; code holds the instructions, eop counts them
typedef struct NUTEXANIMPROG_s {
    struct NUTEXANIMPROG_s *succ;
    struct NUTEXANIMPROG_s *prev;
    char name[32];
    int on_sig[NTA_SIGNALS];  // where the program goes on when a signal comes; -1: nowhere
    int off_sig[NTA_SIGNALS]; // and when it goes
    int on_mask;
    int off_mask;
    short xdef_ids[32];
    short xdef_addrs[32];
    int xdef_cnt;
    short eop;
    unsigned short dynalloc : 1;
    short scriptmask; // the program runs when NuTexAnimProcessEx is called with one of these bits
    NuTexAnimCode code;
} NUTEXANIMPROG;

// a program that runs
typedef struct NUTEXANIMENV_s {
    NUTEXANIMPROG *prog;
    int pc; // the place of the next instruction
    int rep_count[NTA_STACK]; // how often each loop still repeats
    int rep_start[NTA_STACK]; // where each loop begins
    int rep_ix; // number of open loops
    int ra[NTA_STACK]; // where each call returns to
    int ra_ix; // number of open calls
    int pause;
    int pause_r;
    int pause_cnt;
    struct NUMTL_s *mtl;
    short *tids;
    int tex_ix;
    unsigned int dynalloc : 1;
} NUTEXANIMENV;

typedef struct NUTEXANIM_s {
    struct NUTEXANIM_s *succ;
    struct NUTEXANIM_s *prev;
    short *tids;
    short numtids;
    unsigned char dynalloc;
    struct NUMTL_s *mtl;
    NUTEXANIMENV *env;
    char *ntaname;
    char *scriptname;
} NUTEXANIM;

typedef struct NuTexAnimList_s {
    NUTEXANIM *head;
    struct NuTexAnimList_s *next;
    struct NuTexAnimList_s *prev;
} NuTexAnimList;

#endif
