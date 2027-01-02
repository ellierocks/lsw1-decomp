#include "types.h"

#include "lsw/listman.h"

struct PoolNode;
struct Pool {
    struct PoolNode *free_head, *free_tail, *used_head, *used_tail;
    u16 count, size, stride, used;
    s32 owner;
};
struct PoolNode { struct Pool* pool; struct PoolNode *next, *prev; u32 flags; };
extern s32 lbl_8040810C;
extern void (*lbl_80407B1C)(void), (*lbl_80407B20)(void);
struct PoolSlot { struct Pool* pool; struct PoolSlot* next; struct PoolSlot* prev; u16 index; u16 flags; };
void fn_800424F4();
extern s32 lbl_8040A434;
void OSReport(void *, ...);
extern s32 lbl_80193898[];
extern s32 lbl_80193B18[];
extern s32 lbl_8040824C;
extern s32 lbl_8040A434;
s32 (*NuErrorProlog(s32 *, s32))();
void fn_800424F4();
extern s32 lbl_8040A434;
extern s32 lbl_8040A494;
extern s32 lbl_8040A498;
extern s32 lbl_8040A49C;
s32 (*NuErrorProlog(s32 *, s32))();
void fn_800424F4();
extern s32 lbl_8040A434;
extern s32 lbl_8040A494;
extern s32 lbl_8040A498;
extern s32 lbl_8040A49C;
extern s32 lbl_8040A4A0;
struct sl_tex_s {
    u8 pad0[0x0C];
    void *f0c;
    u8 pad10[0x28];
    void *f38;
};
void NuFileWrite(s32);
s32 fn_80024DC8(s32, void **, void **);
struct sl_tex_s *fn_80033FF0(s32);
struct sl_blk20 { u8 b[0x20]; };
struct sl_card_stat_s {
    u8 pad0[0x2E];
    s8 bannerFormat;
    u8 pad2f;
    u32 iconAddr;
    u16 iconFormat;
    u16 iconSpeed;
    u32 commentAddr;
    u8 pad3c[0x30];
};
/* 32-byte card comment/title text; word aligned so the copies use lwz/stw. */
struct sl_card_text {
    char text[32];
} __attribute__((aligned(4)));
/* .bss: retail range, address order (tools/bss_promote.py) */
/* CARD_WORKAREA_SIZE (0xA000) is split at +0x7C because ngcapi's &pads[3] points to 0x802895DC. */
s32 lbl_80289560[0x7C / sizeof(s32)] __attribute__((aligned(32), section(".bss")));
u8 lbl_802895DC[0x9F84] __attribute__((section(".bss")));
struct sl_blk20 lbl_80293560 __attribute__((section(".bss")));
struct sl_blk20 lbl_80293580 __attribute__((section(".bss")));
s32 lbl_802935A0[0x640 / sizeof(s32)] __attribute__((section(".bss")));
u8 lbl_80293BE0[0x59C0] __attribute__((section(".bss")));
s32 lbl_802995A0[0x400 / sizeof(s32)] __attribute__((section(".bss")));
s32 lbl_802999A0[0x200 / sizeof(s32)] __attribute__((section(".bss")));
s32 lbl_80299BA0[0x4 / sizeof(s32)] __attribute__((section(".bss")));
s32 lbl_80299BA4[0x10 / sizeof(s32)] __attribute__((section(".bss")));
struct sl_card_stat_s lbl_80299BB4[0x6C / sizeof(struct sl_card_stat_s)] __attribute__((section(".bss")));
extern s32 lbl_80408248;
s32 CARDFormatAsync(s32, void *);
void fn_80043040(void);
extern s32 lbl_8040A438;
extern s32 lbl_8040A440;
extern s32 lbl_8040A444;
static inline void sl_card_error(s32 res)
{
    switch (res) {
    case -128:
        lbl_8040A434 = 0x15;
        break;
    case -3:
        lbl_8040A434 = 0x16;
        break;
    case -6:
        lbl_8040A434 = 0x17;
        break;
    case -5:
        lbl_8040A434 = 0x18;
        break;
    case -2:
        lbl_8040A434 = 0x19;
        break;
    case -13:
        lbl_8040A434 = 0x1A;
        break;
    }
}
s32 CARDDeleteAsync(s32, void *, void *);
s32 CARDOpen(s32, void *, void *);
s32 CARDReadAsync(void *, void *, s32, s32, void *);
s32 CARDCreateAsync(s32, void *, s32, void *, void *);
extern s32 lbl_8040A458;
extern s32 lbl_8040A460;
extern s32 lbl_8040A468;
s32 CARDFreeBlocks(s32, s32 *, s32 *);
s32 CARDSetStatusAsync(s32, s32, void *, void *);
extern s32 lbl_8040A448;
extern s32 lbl_8040A44C;
extern s32 lbl_8040A46C;
extern s32 lbl_8040A470;
s32 CARDMountAsync(s32, void *, void *, void *);
s32 CARDGetSerialNo(s32, void *);
void fn_80042FC8(void);
extern s32 lbl_8034705C[];
extern s32 lbl_80408240;
extern s32 lbl_8040A450;
extern s32 lbl_8040A454;
extern s32 lbl_8040A474;
extern s32 lbl_8040A478;
extern s32 lbl_8040A47C;
extern s32 lbl_8040A480;
extern s32 lbl_8040A488;
extern s32 lbl_8040A48C;
extern s32 lbl_8040A490;
extern s32 lbl_80408210;
extern s32 lbl_80408214;
extern s32 lbl_80408218;
extern s32 lbl_8040821C;
extern s32 lbl_80408220;
extern s32 lbl_80408224;
extern s32 lbl_8040822C;
extern s32 lbl_80408230;
extern s32 lbl_80408238;
extern s32 lbl_8040AE0C;
extern s32 lbl_8040ADF8;
extern s32 lbl_8040A45C;
struct sl_blk400 { u8 b[0x400]; };
struct sl_blk200 { u8 b[0x200]; };
extern s32 lbl_80347068[];
extern s32 lbl_8040A498;
extern s32 lbl_8040A49C;
void* memset(void*, s32, u32);
void* memcpy(void*, const void*, u32);
s32 CARDWriteAsync(void*, void*, s32, s32, void*);
extern s32 lbl_8040A430;
extern s32 lbl_8040A43C;
extern s32 lbl_8040A464;
s32 CARDProbeEx(s32, s32*, s32*);
s32 CARDCheckAsync(s32, void*);
s32 CARDClose(void*);
s32 CARDUnmount(s32);
s32 fn_800414F8(void);
s32 fn_80041E30(void);
static inline s32 sl_card_poll(void)
{
    if (lbl_8040A444 == 0) {
        return -1;
    }
    lbl_8040A440 = lbl_8040A448;
    if (lbl_8040A440 != 0) {
        sl_card_error(lbl_8040A440);
        return 0;
    }
    return 1;
}
static inline void sl_card_release(void)
{
    if (lbl_8040A458 != 0) {
        CARDClose(lbl_80299BA0);
        lbl_8040A458 = 0;
        lbl_8040A460 = 0;
        lbl_8040A45C = 0;
    }
    if (lbl_8040A450 != 0) {
        CARDUnmount(0);
        lbl_8040A450 = 0;
    }
}
/* Salvaged from hillclimb run hc-20261127-023020 (PR #222), adapted to the
 * declarations above. */
void CARDInit(void);
extern s32 lbl_80408244;

#define ALIGN(x, a) (((x) + ((a) - 1)) & ~((a) - 1))

extern volatile int nu_current_thread_id asm("lbl_8040810C");

LISTHEAD *NuLstCreateBuff(int count, int itemsize, int *buffer, int *end, int align) {
    LISTHEAD *list = 0;
    LISTNODE *node;
    LISTNODE *next;
    int nodesize;
    int size;
    int limit;
    int i;

    limit = *end;
    nodesize = ALIGN(itemsize + (int)sizeof(LISTNODE), align);
    *buffer = (*buffer + (align - 1)) & -align;
    size = count * nodesize + sizeof(LISTHEAD);
    if ((unsigned int)size < limit - *buffer) {
        list = (LISTHEAD *)*buffer;
        *buffer = (int)list + size;
        list->free = (LISTNODE *)(list + 1);
        node = (LISTNODE *)(list + 1);
        list->first = 0;
        list->last = 0;
        list->count = count;
        list->itemsize = itemsize;
        list->nodesize = nodesize;
        list->nused = 0;
        next = (LISTNODE *)((char *)node + nodesize);
        for (i = 1; i < count; i++) {
            node->next = next;
            node->u.index = i - 1;
            node->list = list;
            node = next;
            next = (LISTNODE *)((char *)node + nodesize);
        }
        node->next = 0;
        list->lastfree = node;
        node->u.index = i - 1;
        node->list = list;
        list->owner = nu_current_thread_id;
    }
    return list;
}

void* NuLstAllocTail(struct Pool* pool)
{
    struct PoolNode* node;
    s32 owner;
    if (pool->free_head) {
        owner = lbl_8040810C;
        if (pool->owner != owner) lbl_80407B1C();
        node = pool->free_head;
        pool->free_head = node->next;
        if (!pool->free_head) pool->free_tail = 0;
        else pool->free_head->prev = 0;
        node->prev = pool->used_tail;
        if (pool->used_tail) pool->used_tail->next = node;
        else pool->used_head = node;
        node->next = 0;
        pool->used_tail = node;
        node->flags |= 0x8000;
        pool->used++;
        if (pool->owner != owner) lbl_80407B20();
        return node + 1;
    } else return 0;
}

void NuLstFree(void* data)
{
    struct PoolNode* node = (struct PoolNode*)data;
    s32 owner = lbl_8040810C;
    struct Pool* pool = (--node)->pool;
    if (pool->owner != owner) lbl_80407B1C();
    if (node->next) node->next->prev = node->prev;
    else pool->used_tail = node->prev;
    if (node->prev) node->prev->next = node->next;
    else pool->used_head = node->next;
    node->prev = pool->free_tail;
    node->next = 0;
    if (pool->free_tail) pool->free_tail->next = node;
    else { pool->free_head = node; pool->free_tail = node; }
    pool->free_tail = node;
    pool->used--;
    node->flags &= ~0x8000;
    if (pool->owner != owner) lbl_80407B20();
}

void *NuLstGetByIdx(void *arg0, s32 arg1) {
    void *temp_r3;

    temp_r3 = arg0 + (((*(s16 *)((s8 *)(arg0) + (0x14))) * arg1) + 0x20);
    if ((*(s32 *)((s8 *)(temp_r3) + (0xC))) & 0x8000) {
        return temp_r3 + 0x10;
    }
    return NULL;
}

void *NuLstGetNext(struct Pool *pool, void *data)
{
    struct PoolNode *node;

    if (data != NULL) {
        node = ((struct PoolNode *)data - 1)->next;
        if (node != NULL) {
            return node + 1;
        }
    } else {
        node = pool->used_head;
        if (node != NULL) {
            return node + 1;
        }
    }
    return NULL;
}

void fn_80040E48(void) {
    s32 *var_r4;

    if ((s32) lbl_8040A434 != (s32) lbl_8040824C) {
        var_r4 = (s32 *)"";
        switch ((s32) lbl_8040A434) {               /* irregular */
        case 1:
            var_r4 = (s32 *)"NGCCARD_STATE_NULL";
            break;
        case 2:
            var_r4 = (s32 *)"NGCCARD_STATE_MOUNT";
            break;
        case 3:
            var_r4 = (s32 *)"NGCCARD_STATE_WAITMOUNT";
            break;
        case 4:
            var_r4 = (s32 *)"NGCCARD_STATE_CHECK";
            break;
        case 5:
            var_r4 = (s32 *)"NGCCARD_STATE_WAITCHECK";
            break;
        case 6:
            var_r4 = (s32 *)"NGCCARD_STATE_OPENFILE";
            break;
        case 7:
            var_r4 = (s32 *)"NGCCARD_STATE_READFILE";
            break;
        case 8:
            var_r4 = (s32 *)"NGCCARD_STATE_WAITREADFILE";
            break;
        case 9:
            var_r4 = (s32 *)"NGCCARD_STATE_CREATE";
            break;
        case 10:
            var_r4 = (s32 *)"NGCCARD_STATE_WAITCREATE";
            break;
        case 11:
            var_r4 = (s32 *)"NGCCARD_STATE_READY";
            break;
        case 12:
            var_r4 = (s32 *)"NGCCARD_STATE_LOAD";
            break;
        case 13:
            var_r4 = (s32 *)"NGCCARD_STATE_SAVE";
            break;
        case 14:
            var_r4 = (s32 *)"NGCCARD_STATE_WAITSAVE";
            break;
        case 15:
            var_r4 = (s32 *)"NGCCARD_STATE_SAVESTATUS";
            break;
        case 16:
            var_r4 = (s32 *)"NGCCARD_STATE_WAITSAVESTATUS";
            break;
        case 17:
            var_r4 = (s32 *)"NGCCARD_STATE_FORMAT";
            break;
        case 18:
            var_r4 = (s32 *)"NGCCARD_STATE_WAITFORMAT";
            break;
        case 19:
            var_r4 = (s32 *)"NGCCARD_STATE_DELETE";
            break;
        case 20:
            var_r4 = (s32 *)"NGCCARD_STATE_WAITDELETE";
            break;
        case 21:
            var_r4 = (s32 *)"NGCCARD_STATE_FATALERROR";
            break;
        case 22:
            var_r4 = (s32 *)"NGCCARD_STATE_NOCARD";
            break;
        case 23:
            var_r4 = (s32 *)"NGCCARD_STATE_BROKEN";
            break;
        case 24:
            var_r4 = (s32 *)"NGCCARD_STATE_IOERROR";
            break;
        case 25:
            var_r4 = (s32 *)"NGCCARD_STATE_WRONGDEVICE";
            break;
        case 26:
            var_r4 = (s32 *)"NGCCARD_STATE_ENCODING";
            break;
        }
        OSReport("%s\n", var_r4);
        lbl_8040824C = lbl_8040A434;
    }
}

/* Retail lbl_80193B1C (0x54 bytes: __FILE__ followed by stripped buffer message). */
static const char lbl_80193B1C[0x54] = "../nu2api.legogc/gamelib/ngc/ngc_obj/../saveload.c\0\0File buffer not large enough\n";

void fn_800410B8(void)
{
    u8 buf[0x1000];
    void *end;
    void *cur;
    s32 tex;

    if (lbl_80408248 != 0) {
        cur = buf;
        end = &end;
        tex = fn_80024DC8(lbl_80408248, &cur, &end);
        if (tex != 0) {
            struct sl_tex_s *info = fn_80033FF0(tex);
            __builtin_memcpy(lbl_802995A0, info->f0c, 0x400);
            __builtin_memcpy(lbl_802999A0, info->f38, 0x200);
            NuFileWrite(tex);
        }
    }
}

void fn_800411EC(s32 unused, const char *asset, const struct sl_card_text *text)
{
    if (lbl_80408244 == 0) {
        CARDInit();
        lbl_80408244 = 1;
    }
    memset(lbl_802935A0, 0, 0x6000);
    lbl_8040A434 = 1;
    lbl_8040A450 = 0;
    lbl_8040A454 = 0;
    lbl_8040A430 = 1;
    lbl_8040A458 = 0;
    lbl_8040A45C = 0;
    lbl_8040A460 = 0;
    lbl_8040A480 = 0;
    lbl_8040A474 = 0;
    lbl_8040A490 = 0;
    lbl_80408248 = (s32)asset;
    memset(&lbl_80293560, 0, sizeof(lbl_80293560));
    memset(&lbl_80293580, 0, sizeof(lbl_80293580));
    if (text != NULL) {
        *(struct sl_card_text *)&lbl_80293560 = text[0];
        *(struct sl_card_text *)&lbl_80293580 = text[1];
    } else {
        lbl_80293560.b[0] = 'X';
        lbl_80293580.b[1] = 'X';
    }
}

s32 NuTexAnimProgReadScript(void)
{
    s32 i;

    lbl_8040A44C = 0;
    if (lbl_8040A438 != 0) {
        sl_card_error(lbl_8040A438);
        return 0;
    }
    lbl_8040A444 = 0;
    lbl_8040A440 = CARDMountAsync(0, lbl_80289560, fn_80042FC8, fn_80043040);
    if (lbl_8040A440 != 0) {
        sl_card_error(lbl_8040A440);
        return 0;
    }
    for (i = 2; i >= 0; i--) {
        lbl_8034705C[i] = 0;
    }
    return 1;
}

s32 fn_800414F8(void)
{
    s32 result;
    s32 state;

    if (lbl_8040A444 == 0) {
        return -1;
    }
    result = lbl_8040A440 = lbl_8040A448;
    if (lbl_80408240 != 0) {
        result = -2;
    }
    lbl_8040A440 = result;
    if (result == -6 || result == -13 || result == 0) {
        lbl_8040A450 = 1;
        if (lbl_8040A440 == 0) {
            lbl_8040A454 = 1;
        }
    }
    if (lbl_8040A440 == -6) {
        lbl_8040A44C = 1;
    }
    if (lbl_8040A440 != -3) {
        lbl_8040A490 = 1;
        if (lbl_8040A480 != 0) {
            /* lbl_8040A478/lbl_8040A488 hold 64-bit card serial numbers (low words at +4). */
            register s32 hi asm("r9") = lbl_8040A488;
            register s32 lo asm("r10") = lbl_8040A48C;
            lbl_8040A474 = lbl_8040A480;
            lbl_8040A478 = hi;
            lbl_8040A47C = lo;
        }
        if (CARDGetSerialNo(0, &lbl_8040A488) == 0) {
            lbl_8040A480 = 1;
            if ((lbl_8040A488 | lbl_8040A48C) == 0) {
                lbl_8040A480 = 0;
            }
        }
    }
    if (lbl_8040A440 == 0) {
        goto ready;
    }
    switch (lbl_8040A440) {
    case -128:
        state = 0x15;
        break;
    case -3:
        state = 0x16;
        break;
    case -5:
        state = 0x18;
        break;
    case -2:
        state = 0x19;
        break;
    case -13:
        state = 0x1A;
        break;
    default:
        return 0;
    case -6:
        goto ready;
    }
    lbl_8040A434 = state;
    return 0;
ready:
    return 1;
}

s32 fn_80041674(void)
{
    if (lbl_8040A444 == 0) {
        return -1;
    }
    lbl_8040A440 = lbl_8040A448;
    if (lbl_8040A448 != 0) {
        sl_card_error(lbl_8040A448);
        return 0;
    }
    lbl_8040A440 = CARDFreeBlocks(0, &lbl_8040A46C, &lbl_8040A470);
    if (lbl_8040A440 != 0) {
        sl_card_error(lbl_8040A440);
        return 0;
    }
    if (lbl_8040A44C != 0) {
        return 2;
    }
    return 1;
}

s32 fn_800417CC(void)
{
    if (lbl_8040A438 != 0) {
        sl_card_error(lbl_8040A438);
        return 0;
    }
    lbl_8040A440 = CARDOpen(0, "FILE_V6", lbl_80299BA0);
    if (lbl_8040A440 != 0 && lbl_8040A440 != -4) {
        sl_card_error(lbl_8040A440);
        return 0;
    }
    if (lbl_8040A440 == 0) {
        lbl_8040A458 = 1;
    }
    return 1;
}

s32 fn_80041914(void)
{
    if (lbl_8040A438 != 0) {
        sl_card_error(lbl_8040A438);
        return 0;
    }
    lbl_8040A444 = 0;
    lbl_8040A440 = CARDCreateAsync(0, "FILE_V6", ((0x5FFF / lbl_8040A468) + 1) * lbl_8040A468, lbl_80299BA0, fn_80043040);
    if (lbl_8040A440 != 0) {
        sl_card_error(lbl_8040A440);
        return 0;
    }
    lbl_8040A458 = 1;
    return 1;
}

s32 fn_80041A74(void)
{
    if (lbl_8040A438 != 0) {
        sl_card_error(lbl_8040A438);
        return 0;
    }
    lbl_8040A444 = 0;
    lbl_8040A440 = CARDDeleteAsync(0, "FILE_V6", fn_80043040);
    if (lbl_8040A440 != 0) {
        sl_card_error(lbl_8040A440);
        return 0;
    }
    lbl_8040A458 = 0;
    lbl_8040A460 = 0;
    return 1;
}

s32 fn_80041BB4(void)
{
    if (lbl_8040A438 != 0) {
        sl_card_error(lbl_8040A438);
        return 0;
    }
    lbl_8040A444 = 0;
    lbl_8040A440 = CARDFormatAsync(0, fn_80043040);
    if (lbl_8040A440 != 0) {
        sl_card_error(lbl_8040A440);
        return 0;
    }
    return 1;
}

s32 fn_80041CE8(void)
{
    if (lbl_8040A438 != 0) {
        sl_card_error(lbl_8040A438);
        return 0;
    }
    lbl_8040A444 = 0;
    lbl_8040A440 = CARDReadAsync(lbl_80299BA0, lbl_802935A0, 0x6000, 0, fn_80043040);
    if (lbl_8040A440 != 0) {
        sl_card_error(lbl_8040A440);
        return 0;
    }
    return 1;
}

s32 fn_80041E30(void)
{
    s32 result;
    s32 *slotPresent;
    u8 *cursor;
    u8 *buffer;
    s32 i;
    u32 size;
    u32 checksum;
    u32 offset;
    u32 storedChecksum;

    if (lbl_8040A444 == 0) {
        return -1;
    }
    result = lbl_8040A440 = lbl_8040A448;
    if (result == 0) {
        goto read_data;
    }
    switch (result) {
    case -128:
        lbl_8040A434 = 0x15;
        break;
    case -3:
        lbl_8040A434 = 0x16;
        break;
    case -6:
        lbl_8040A434 = 0x17;
        break;
    case -5:
        lbl_8040A434 = 0x18;
        break;
    case -2:
        lbl_8040A434 = 0x19;
        break;
    case -13:
        lbl_8040A434 = 0x1A;
        break;
    default:
        break;
    }
    return 0;

read_data:
    cursor = (u8 *)lbl_802935A0;
    slotPresent = lbl_8034705C;
    cursor += 0x640;
    for (i = 0; i < 3; i++) {
        *slotPresent++ = *(s32 *)cursor;
        cursor += sizeof(s32);
    }
    for (i = 0; i < 3; i++) {
        if (lbl_8034705C[i] != 0) {
            lbl_80347068[i] = *(s32 *)cursor;
        }
        cursor += 0x1C04;
    }
    checksum = 0xDEADBEEF;
    buffer = (u8 *)lbl_802935A0;
    offset = 0;
    size = cursor - buffer;
    storedChecksum = *(u32 *)cursor;
    if (offset < size) {
        do {
            u8 byte = buffer[offset];
            offset++;
            checksum += byte;
        } while (offset < size);
    }
    if (storedChecksum != checksum) {
        lbl_8040A460 = 1;
    } else {
        lbl_8040A460 = 0;
    }
    lbl_8040A45C = 1;
    return 1;
}

s32 fn_80041F98(void)
{
    u8* p;
    s32 i;
    u32 sum;
    u32 n;
    u32 len;

    if (lbl_8040A438 != 0) {
        sl_card_error(lbl_8040A438);
        return 0;
    }
    lbl_8034705C[lbl_8040A494] = 1;
    lbl_80347068[lbl_8040A494] = lbl_8040A4A0;
    p = (u8*)lbl_802935A0;
    *(struct sl_blk20*)p = lbl_80293560;
    p += 0x20;
    *(struct sl_blk20*)p = lbl_80293580;
    p += 0x20;
    *(struct sl_blk400*)p = *(struct sl_blk400*)lbl_802995A0;
    p += 0x400;
    *(struct sl_blk200*)p = *(struct sl_blk200*)lbl_802999A0;
    p += 0x200;
    for (i = 0; i < 3; i++) {
        *(s32*)p = lbl_8034705C[i];
        p += 4;
    }
    for (i = 0; i <= 2; i++) {
        if (i == lbl_8040A494) {
            *(s32*)p = lbl_8040A4A0;
        }
        p += 4;
        if (i == lbl_8040A494) {
            memset(p, 0, 0x1c00);
            memcpy(p, (void*)lbl_8040A498, lbl_8040A49C);
        }
        p += 0x1c00;
    }
    {
        u8* q = (u8*)lbl_802935A0;
        sum = 0xdeadbeef;
        len = p - q;
        for (n = 0; n < len; n++) {
            sum += q[n];
        }
    }
    *(u32*)p = sum;
    lbl_8040A444 = 0;
    lbl_8040A440 = CARDWriteAsync(lbl_80299BA0, lbl_802935A0, 0x6000, 0, fn_80043040);
    if (lbl_8040A440 != 0) {
        sl_card_error(lbl_8040A440);
        return 0;
    }
    return 1;
}

s32 fn_80042378(void)
{
    if (lbl_8040A438 != 0) {
        sl_card_error(lbl_8040A438);
        return 0;
    }
    lbl_80299BB4[0].iconFormat = (lbl_80299BB4[0].iconFormat & ~3) | 1;
    lbl_80299BB4[0].iconAddr = 0x40;
    lbl_80299BB4[0].iconSpeed |= 3;
    lbl_80299BB4[0].bannerFormat &= ~4;
    lbl_80299BB4[0].commentAddr = 0;
    lbl_8040A444 = 0;
    CARDSetStatusAsync(0, lbl_80299BA4[0], lbl_80299BB4, fn_80043040);
    if (lbl_8040A440 != 0) {
        sl_card_error(lbl_8040A440);
        return 0;
    }
    return 1;
}

void fn_800424F4(void)
{

    switch (lbl_8040A434) {
    case 2: case 3: case 4: case 5: case 6:
        lbl_80408210 = 3;
        lbl_80408214 = 0;
        break;
    case 1:
    case 9: case 10:
    case 0xc: case 0xd: case 0xe: case 0xf: case 0x10: case 0x11: case 0x12: case 0x13:
        lbl_80408214 = lbl_80408210 = 0;
        break;
    case 0x16: case 0x17: case 0x18: case 0x19: case 0x1a:
        lbl_80408210 = 1;
        lbl_80408214 = 3;
        break;
    case 0xb:
    case 0x15:
        lbl_80408210 = 1;
        lbl_80408214 = 0;
        break;
    }
    lbl_80408218 = 0;
    lbl_8040821C = -1;
    lbl_80408220 = 0;
    lbl_80408230 = 0;
    lbl_8040822C = 0;
    lbl_8040AE0C = 0;
    lbl_80408238 = 0;
    lbl_8040ADF8 = 0;
    lbl_80408224 = 0;
    if (lbl_8040A490 == 1) {
        lbl_80408224 = lbl_8040A490;
        if (lbl_8040A474 != 0 && lbl_8040A480 != 0 && lbl_8040A478 == lbl_8040A488 && lbl_8040A47C == lbl_8040A48C) {
            lbl_80408224 = 0;
        }
    }
    lbl_8040A490 = 0;
    if (lbl_8040A434 == 0x19) {
        lbl_8040821C = 1;
        return;
    }
    if (lbl_8040A434 == 0x18) {
        lbl_8040821C = 3;
        return;
    }
    if (lbl_8040A450 != 0) {
        lbl_8040821C = 2;
        if (lbl_8040A470 <= 0 || lbl_8040A468 == 0) {
            lbl_80408218 = 0;
        } else {
            lbl_80408218 = lbl_8040A46C / lbl_8040A468;
        }
        if (lbl_8040A454 != 0) {
            lbl_80408220 = 1;
        }
        if (lbl_8040A458 != 0) {
            lbl_8040822C = 1;
            if (lbl_8040A460 != 0) {
                lbl_8040AE0C = 1;
            }
        }
        if (lbl_8040A458 != 0 && lbl_8040A460 == 0 && lbl_8040A45C != 0) {
            lbl_80408230 = 1;
        }
        if ((lbl_8040A434 >= 0xd && lbl_8040A434 <= 0x10) || lbl_8040A434 == 9 || lbl_8040A434 == 0xa
            || lbl_8040A434 == 0x11 || lbl_8040A434 == 0x12 || lbl_8040A434 == 0x13 || lbl_8040A434 == 0x14) {
            lbl_80408238 = 1;
        }
        if ((lbl_8040A434 >= 2 && lbl_8040A434 <= 5) || lbl_8040A434 == 7 || lbl_8040A434 == 8) {
            lbl_8040ADF8 = 1;
        }
    }
}

void fn_80042730(void)
{
    s32 next;
    s32 res;
    s32 r;
    s32 st;
    s32 i;
    u8* p;

    do {
        r = CARDProbeEx(0, &lbl_8040A464, &lbl_8040A468);
    } while (r == -1);
    if (lbl_80408240 != 0) {
        r = -2;
    }
    st = r;
    if (st == 0 && lbl_8040A468 > 0x2000) {
        st = -2;
    }
    lbl_8040A438 = st;
    if (lbl_8040A430 != 0 || st != lbl_8040A43C) {
        lbl_8040A434 = 2;
    }
    res = 0;
    lbl_8040A43C = lbl_8040A438;
    fn_80040E48();
    switch (lbl_8040A434) {
    case 1:
        break;
    case 2:
        sl_card_release();
        res = NuTexAnimProgReadScript();
        next = 3;
        break;
    case 3:
        res = fn_800414F8();
        next = 4;
        break;
    case 4:
        lbl_8040A444 = 0;
        st = CARDCheckAsync(0, fn_80043040);
        lbl_8040A440 = st;
        if (st != 0) {
            sl_card_error(st);
            res = 0;
        } else {
            res = 1;
        }
        next = 5;
        break;
    case 5:
        res = fn_80041674();
        if (res == 2) {
            next = 2;
            res = 1;
        } else {
            next = 6;
        }
        break;
    case 6:
        res = fn_800417CC();
        next = 0xb;
        if (lbl_8040A458 != 0) {
            next = 7;
        }
        break;
    case 7:
        res = fn_80041CE8();
        next = 8;
        break;
    case 8:
        res = fn_80041E30();
        next = 0xb;
        break;
    case 9:
        res = fn_80041914();
        next = 0xa;
        break;
    case 10:
        res = sl_card_poll();
        next = 0xd;
        break;
    case 11:
        break;
    case 12:
        p = lbl_80293BE0;
        for (i = 0; i < 3; i++) {
            p += 4;
        }
        for (i = 0; i <= 2; i++) {
            p += 4;
            if (i == lbl_8040A494) {
                memcpy((void*)lbl_8040A498, p, lbl_8040A49C);
            }
            p += 0x1c00;
        }
        res = 1;
        next = 0xb;
        break;
    case 13:
        res = fn_80041F98();
        next = 0xe;
        break;
    case 14:
        res = sl_card_poll();
        next = 0xf;
        break;
    case 15:
        res = fn_80042378();
        next = 0x10;
        break;
    case 16:
        res = sl_card_poll();
        next = 2;
        break;
    case 17:
        res = fn_80041BB4();
        next = 0x12;
        break;
    case 18:
        res = sl_card_poll();
        next = 2;
        break;
    case 19:
        res = fn_80041A74();
        next = 0x14;
        break;
    case 20:
        res = sl_card_poll();
        next = 2;
        break;
    case 21:
        sl_card_release();
        break;
    case 22:
        sl_card_release();
        break;
    case 23:
        break;
    case 24:
        sl_card_release();
        break;
    case 25:
        sl_card_release();
        break;
    case 26:
        break;
    }
    if (res == 1) {
        lbl_8040A434 = next;
    }
    lbl_8040A430 = 0;
    fn_800424F4();
}
s32 fn_80042E20(void)
{
    return 0;
}

void fn_80042E28(void) {
    if (((s32) lbl_8040A434 == 0xB) || ((s32) lbl_8040A434 == 0x1A) || ((s32) lbl_8040A434 == 0x17)) {
        lbl_8040A434 = 0x11;
        fn_800424F4();
    }
}

void fn_80042E6C(s32 arg0, s32 arg1, s32 arg2) {
    if (arg2 > 0x1C00) {
        NuErrorProlog((s32 *)lbl_80193B1C, 0x73E)((s32 *)"Save data too large\n");
        return;
    }
    if ((s32) lbl_8040A434 == 0xB) {
        lbl_8040A494 = arg0;
        lbl_8040A434 = 0xC;
        lbl_8040A498 = arg1;
        lbl_8040A49C = arg2;
        fn_800424F4();
    }
}

/* Extra TU stripped data: randtab.c and unreferenced header copies/pools (0x80193B90..0x80193D68). */
static const char unk_80193B90[] = "../nu2api.legogc/numath/ngc/VuMath.h";

static const char unk_80193BB8[] = "VuMtxInitRot NOT fully implemented!";

static const char unk_80193BDC[] = "../nu2api.legogc/gamelib/ngc/ngc_obj/../randtab.c";

static const char unk_80193C10[] = "data\\rand.dat";

static const char unk_80193C20[] = "../nu2api.legogc/numath/ngc/VuMath.h";

static const char unk_80193C48[] = "VuMtxInitRot NOT fully implemented!";

static const char unk_80193C6C[] = "to many sections/n";

static const u32 unk_80193C80[18] = { 0x3F000000, 0x3F800000, 0, 0, 0x43300000, 0x80000000, 0x3F000000, 0, 0x43300000, 0x80000000, 0, 0x3F800000, 0x40000000, 0xBF800000, 0x40400000, 0x3E800000, 0, 0x3F800000 };

static const char unk_80193CC8[] = "../nu2api.legogc/numath/ngc/VuMath.h";

static const char unk_80193CF0[] = "VuMtxInitRot NOT fully implemented!";

static const u32 unk_80193D14[21] = { 0, 0x40A00000, 0, 0x43300000, 0x80000000, 0, 0x40A00000, 0x43300000, 0x80000000, 0x4B189680, 0xCB189680, 0, 0x40A00000, 0x49F42400, 0x3F000000, 0x3F800000, 0x4B189680, 0xCB189680, 0x49F42400, 0x3F000000, 0x3F800000 };

void fn_80042EE0(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (arg2 > 0x1C00) {
        NuErrorProlog((s32 *)lbl_80193B1C, 0x76B)((s32 *)"Save data too large\n");
        return;
    }
    if ((s32) lbl_8040A434 == 0xB) {
        lbl_8040A494 = arg0;
        lbl_8040A434 = 0xD;
        lbl_8040A498 = arg1;
        lbl_8040A49C = arg2;
        lbl_8040A4A0 = arg3;
        fn_800424F4();
    }
}
