#ifndef LSW_GSFRAME_H
#define LSW_GSFRAME_H

#include "lsw/nu2compiler.h"

/* What the hardware reads: registers of the GS, tags of the GIF and of the DMA controller. */
// where the GS draws to: its register FRAME; the names are those of the GS manual's fields: FBP, FBW, PSM, FBMSK
typedef struct {
    uint64 base : 9;
    uint64 unused9 : 7;
    uint64 width : 6;
    uint64 unused22 : 2;
    uint64 format : 6;
    uint64 unused30 : 2;
    uint64 mask : 32;
} NuGsFrame;

// the tag that stands in front of data for the GIF
typedef union {
    struct {
        uint64 low;
        uint64 regs;
    };
    struct {
        uint64 loops : 15;
        uint64 end : 1;
        uint64 unused : 30;
        uint64 pre : 1;
        uint64 primitive : 11;
        uint64 format : 2;
        uint64 registers : 4;
        uint64 register0 : 4;
        uint64 register1 : 4;
        uint64 register2 : 4;
        uint64 register3 : 4;
        uint64 register4 : 4;
        uint64 register5 : 4;
        uint64 register6 : 4;
        uint64 register7 : 4;
        uint64 register8 : 4;
        uint64 register9 : 4;
        uint64 register10 : 4;
        uint64 register11 : 4;
        uint64 register12 : 4;
        uint64 register13 : 4;
        uint64 register14 : 4;
        uint64 register15 : 4;
    } bits; // the names are those of the GS manual's fields: NLOOP, EOP, PRE, PRIM, FLG, NREG
} GIFTAG;

// which pixels the GS draws: its register TEST; the names are those of the GS manual's fields
typedef struct {
    uint64 ATE : 1;
    uint64 ATST : 3;
    uint64 AREF : 8;
    uint64 AFAIL : 2;
    uint64 DATE : 1;
    uint64 DATM : 1;
    uint64 ZTE : 1;
    uint64 ZTST : 2;
} NuGsTest;

// a tag of the DMA controller, with two codes for the VIF; the names are the EE manual's fields
typedef struct DMATAG_s {
    unsigned short count; // quadwords behind it
    // the controller takes only its two highest bits; the engine writes what the packet is for (DMA_MARK_...,
    // DLIST_...)
    unsigned char priority;
    unsigned char id;
    void *address;
    int code0;
    int code1;
} DMATAG;

#endif
