#ifndef LSW_NUFPARTYPES_H
#define LSW_NUFPARTYPES_H

/* The reader of text files, NuFPar... (nufpar.c). The names of the types and members are Wreckless's, but for name and
   encoding, which are ours. */
#define FPAR_LINE_SIZE 257
#define FPAR_COMMAND_SETS 8

struct NUFPAR_s;

// A command and what is called for it. A row of them ends with fname 0
typedef struct NUFPCOMJMP_s {
    char *fname;
    void (*func)(struct NUFPAR_s *fp);
} NUFPCOMJMP;

// Text with one byte or two bytes a letter
typedef union NuFParText_s {
    char bytes[FPAR_LINE_SIZE * 2];
    unsigned short wide[FPAR_LINE_SIZE];
} NuFParText;

typedef struct NUFPAR_s {
    char *fbuff;                                        // a piece of the file; 0: this parser is free
    int fh;                                             // NUFILE
    char name[0x100];                                   // of the file
    NuFParText lbuff;                                   // the line
    NuFParText wbuff;                                   // the last word
    int line_num;
    int line_pos;                                       // where the next word begins, in letters
    int cpos;                                           // the place in the file
    // the places in the file of the first and the last byte in fbuff
    int buffstart;
    int buffend;
    NUFPCOMJMP *comstack[FPAR_COMMAND_SETS];            // the commands that are known; the last ones count
    int compos;                                         // the last of comstack, -1: none
    int size;                                           // of the file
    int encoding;                                       // NuFParEncoding
} NUFPAR;

#endif
