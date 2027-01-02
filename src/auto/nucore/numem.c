#include "types.h"
#include "nucore/numem.h"
#include "nucore/nufile.h"

/* Retail pool opens with 4 pad bytes, then the VuMath.h copy. */
static const u32 unk_8018D398[1] __attribute__((section(".rodata"))) = { 0 };
static const char unk_8018D39C[] = "../nu2api.legogc/numath/ngc/VuMath.h";
static const char unk_8018D3C4[] = "VuMtxInitRot NOT fully implemented!";

struct numem_req_s {
    s32 result;
    s32 size;
};

/* NuMemAlloc/NuMemFree: 0x20-byte debug header, then the user payload. */
struct numem_block_s {
    struct numem_block_s* next;
    struct numem_block_s* prev;
    s32 line;
    s32 serial;
    s32 size;
    u8 guard[12];
};
struct numem_arena_s {
    u8 unknown00[4];
    s32 remaining;
    u8* cursor;
};
extern struct numem_block_s* lbl_80407A98;
extern s32 lbl_80407A9C;
extern struct numem_arena_s* lbl_80407AA0;
extern s32 lbl_80407AA4;
extern struct memexternal_s* lbl_80407AA8;
extern void* lbl_80407AAC;
extern s32 lbl_80407AB0;
extern s32 lbl_80407AB4;
void NuHeapFree(void* heap, void* block);
void free(void* block);
s32 memcmp(void* a, void* b, u32 size);
struct numem_guard_s { s32 a, b, c; };
extern struct numem_guard_s lbl_801B0640[];
extern struct numem_guard_s lbl_801B0650[];
void* NuHeapAllocAligned(void* heap, s32 size, s32 align);
void* malloc(s32 size);
u32 strlen(char* s);
void* memset(void* p, s32 v, u32 size);
char* strcpy(char* dst, char* src);
void (*NuErrorProlog(char* file, s32 line))();
void (*NuDebugMsgProlog(char* file, s32 line))();
/* Retail lbl_8018D3E8 (0x54 bytes: __FILE__ followed by stripped NuMemAlloc message). */
static const char lbl_8018D3E8[0x54] = "../nu2api.legogc/nucore/ngc_obj/../numem.c\0\0NuMemAlloc : Failed to alloc %d bytes!";
static const char lbl_8018D43C[] = "Warning - alloc > 32MB %d @ %d";
void NuFParDestroy(struct numem_req_s* req)
{
    s32 size = req->size;
    req->result = 0;
    NuFileClose(size);
}


void* NuMemAlloc(s32 size, char* file, s32 line)
{
    struct numem_block_s* block;
    u8* payload;
    u8* result;
    s32 end;
    if (size <= 0) {
        NuErrorProlog((char*)lbl_8018D3E8, 0x1a4)("Alloc failed %d requested at : %s (%d)", size, file, line);
    }
    if (lbl_80407AA8) {
        lbl_80407AA8->ptr->addr = (lbl_80407AA8->ptr->addr + 15) & ~15;
        if ((u32)(lbl_80407AA8->end.addr - lbl_80407AA8->ptr->addr) >= (u32)size) {
            result = lbl_80407AA8->ptr->bytes;
            lbl_80407AA8->ptr->bytes = result + size;
            return result;
        }
        NuErrorProlog((char*)lbl_8018D3E8, 0x1b9)("External memory alloc of %d bytes failed at: %s (%d).", size, file, line);
failed:
        return 0;
    }
    if (lbl_80407AA0) {
        u8* cursor;
        size = (size + 15) & ~15;
        if (size >= lbl_80407AA0->remaining) goto failed;
        cursor = lbl_80407AA0->cursor;
        lbl_80407AA0->remaining -= size;
        lbl_80407AA0->cursor = cursor + size;
        return cursor;
    }
    if (lbl_80407AAC) {
        block = NuHeapAllocAligned(lbl_80407AAC, strlen(file) + size + 0x2d, 4);
    } else {
        block = malloc(strlen(file) + size + 0x2d);
    }
    result = (u8*)block;
    end = block == 0;
    if (end) {
        NuDebugMsgProlog((char*)lbl_8018D3E8, 0x1d1)("Alloc failed %d requested at : %s (%d)", size, file, line);
        NuErrorProlog((char*)lbl_8018D3E8, 0x1d2)("Alloc failed %d requested at : %s (%d)", size, file, line);
    } else {
        struct numem_guard_s* tail;
        payload = (u8*)(block + 1);
        memset(block, 0, strlen(file) + size + 0x2d);
        lbl_80407A9C += size;
        block->size = size;
        *(struct numem_guard_s*)block->guard = lbl_801B0640[0];
        tail = (struct numem_guard_s*)(payload + size);
        *tail = lbl_801B0650[0];
        strcpy((char*)(tail + 1), file);
        block->line = line;
        block->serial = lbl_80407AA4++;
        block->next = lbl_80407A98;
        if (lbl_80407A98) lbl_80407A98->prev = block;
        block->prev = 0;
        lbl_80407A98 = block;
        result = payload;
    }
    end = (s32)result + size;
    if (end > lbl_80407AB0) lbl_80407AB0 = end;
    if (end > lbl_80407AB4) lbl_80407AB4 = end;
    if (end > 0x2000000) {
        NuDebugMsgProlog((char*)lbl_8018D3E8, 0x1fa)(lbl_8018D43C, size, result);
    }
    return result;
}


void NuMemFree(void* data, char* file, s32 line)
{
    struct numem_block_s* block;
    if (lbl_80407AA8) {
        NuErrorProlog((char*)lbl_8018D3E8, 0x268)("cannot free while memexternal active");
    }
    if (!data) {
        NuDebugMsgProlog((char*)lbl_8018D3E8, 0x26b)("Invalid Free attempted at : %s (%d)", file, line);
    } else {
        block = (struct numem_block_s*)((u8*)data - 0x20);
        if (memcmp((u8*)data + block->size, lbl_801B0650, 12)) {
            NuDebugMsgProlog((char*)lbl_8018D3E8, 0x273)("Mem Block tail overwritten %s (%d)", file, line);
        }
        if (memcmp((u8*)data - 12, lbl_801B0640, 12)) {
            NuDebugMsgProlog((char*)lbl_8018D3E8, 0x277)("Mem Block header overwritten %s (%d)", file, line);
        }
        if (!block->next) {
            if (!block->prev) {
                NuDebugMsgProlog((char*)lbl_8018D3E8, 0x27a)("Attempted to free already free memory %s (%d)", file, line);
            }
            if (!block->next) goto unlinked;
        }
        block->next->prev = block->prev;
unlinked:
        if (block->prev) {
            block->prev->next = block->next;
        } else {
            lbl_80407A98 = block->next;
        }
        {
            s32 remaining = lbl_80407A9C - block->size;
            block->next = 0;
            block->prev = 0;
            lbl_80407A9C = remaining;
        }
        if (lbl_80407AAC) {
            NuHeapFree(lbl_80407AAC, block);
        } else {
            free(block);
        }
    }
}




/* Stripped strings (0x8018D584..0x8018D5DC; unreferenced). */
static const char unk_8018D584[] = "Mem Block tail overwritten (@%d) [%s(%d)]";
static const char unk_8018D5B0[] = "Mem Block header overwritten (@%d) [%s(%d)]";

/* Historical symbol: walk and validate the debug allocation list. */
void NuTexAnimProgAssembleEnd(s32 minimumSize)
{
    struct numem_block_s* block = lbl_80407A98;
    char* name;
    while (block) {
        name = (char*)block + block->size + 0x2c;
        if (block->size >= minimumSize) {
            NuDebugMsgProlog((char*)lbl_8018D3E8, 0x2c6)("Mem block not released %s(%d)[CNT:%d] ->%d bytes", name, block->line, block->serial, block->size);
        }
        if (block->next == (struct numem_block_s*)0xfefefefe) {
            NuErrorProlog((char*)lbl_8018D3E8, 0x2c9)("Next memlist pointer is duff");
        }
        if (block->next && block->next->next == (struct numem_block_s*)0xfefefefe) {
            NuErrorProlog((char*)lbl_8018D3E8, 0x2cd)("Next but one memlist pointer is duff");
        }
        block = block->next;
    }
    NuDebugMsgProlog((char*)lbl_8018D3E8, 0x2d1)("Total allocated memory %d", lbl_80407A9C);
}

/* Stripped strings and extra TU data (0x8018D674..0x8018D840; unreferenced). */
static const char unk_8018D674[] = "numeminit is empty and someone just used it";
static const char unk_8018D6A0[] = "../nu2api.legogc/numath/ngc/VuMath.h";
static const char unk_8018D6C8[] = "VuMtxInitRot NOT fully implemented!";
static const char unk_8018D6EC[] = "../nu2api.legogc/nucore/ngc_obj/../numemblk.c";
static const char unk_8018D71C[] = "../nu2api.legogc/numath/ngc/VuMath.h";
static const char unk_8018D744[] = "VuMtxInitRot NOT fully implemented!";
static const char unk_8018D768[] = "../nu2api.legogc/nucore/ngc_obj/../numemhi.c";
static const char unk_8018D798[] = "NuAllocHighInit : Already initialised\n";
static const char unk_8018D7C0[] = "NuAllocHigh : request for 0 bytes of memory denied";
static const char unk_8018D7F4[] = "../nu2api.legogc/numath/ngc/VuMath.h";
static const char unk_8018D81C[] = "VuMtxInitRot NOT fully implemented!";
