#include "nucore/nufilepak.h"
#include "numath/VuMath.h"

#include "lsw/numtltypes.h"
#include "lsw/nufilepak.h"

extern s32 lbl_80407AD8;

#define FILE_NAME "../nu2api.legogc/nucore/ngc_obj/../nufilepak.c"
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MESSAGE_(line) NuDebugMsgProlog_(FILE_NAME, line)

extern int fpk_err asm("lbl_80407AD8");
extern ErrorFunction *NuDebugMsgProlog_(char *file, int line) asm("NuDebugMsgProlog");
extern int NuFileLoadBufferVP_(char *name, variptr_t *buffer, variptr_t *buffer_end) asm("NuFileLoadBufferVP");

static inline unsigned int byte_sum(void *data, int size) {
    unsigned int sum = FILEPAK_PLAIN;
    unsigned char *byte = data;

    while (size != 0) {
        size--;
        sum += *byte++;
    }
    return sum;
}

static inline void decrypt_(NuFilePak *pak, unsigned int size, unsigned char *key, int key_size) {
    int i = 0;
    unsigned char *byte = (unsigned char *)pak->body.key.items;

    size -= 24;
    while (size != 0) {
        size--;
        *byte -= key[i];
        i++;
        if (i >= key_size) {
            i = 0;
        }
        byte++;
    }
    pak->body.key.flags &= ~FILEPAK_ENCRYPTED;
}

NuFilePak *NuFilePakLoadKey(char *name, variptr_t *buffer, variptr_t buffer_end, int align, unsigned char *key,
    int key_size) {
    NuFilePak *pak;
    int start;
    int size;
    unsigned int expected;

    fpk_err = FPK_OK;
    if (align > FILEPAK_MAX_ALIGN) {
        MESSAGE_(156)("alignment granularity exceeds FILEPAK_MAX_ALIGN");
        fpk_err = FPK_ERROR_SIZE;
        return 0;
    }
    align = MAX(align, 4);
    start = buffer->address - 1;
    start += align;
    buffer->address = start & -align;
    pak = buffer->any;
    size = NuFileLoadBufferVP_(name, buffer, &buffer_end);
    if (size == 0) {
        fpk_err = FPK_ERROR_LOAD;
        return 0;
    }
    if (size != pak->size) {
        MESSAGE_(172)("fpk file Size mismatch - should not be possible");
        fpk_err = FPK_ERROR_SIZE;
        return 0;
    }
    switch (pak->version) {
    case FILEPAK_PLAIN:
        break;
    case FILEPAK_WITH_SUM:
        expected = pak->body.sum.checksum;
        pak->body.sum.checksum = 0;
        if (expected != byte_sum(pak, size)) {
            MESSAGE_(186)("Checksum failed");
            fpk_err = FPK_ERROR_CHECKSUM;
            return 0;
        }
        break;
    case FILEPAK_WITH_KEY:
        expected = pak->body.key.checksum;
        pak->body.key.checksum = 0;
        if (expected != byte_sum(pak, size)) {
            MESSAGE_(197)("Checksum failed");
            fpk_err = FPK_ERROR_CHECKSUM;
            return 0;
        }
        if (pak->body.key.flags & FILEPAK_ENCRYPTED) {
            if (key == 0) {
                MESSAGE_(204)("no key supplied but file is encrypted");
                fpk_err = FPK_ERROR_KEY;
                return 0;
            }
            decrypt_(pak, size, key, key_size);

            expected = pak->body.key.plain_checksum;
            pak->body.key.plain_checksum = 0;
            if (expected != byte_sum(pak, size)) {
                MESSAGE_(213)("Key Mismatch");
                fpk_err = FPK_ERROR_KEY;
                return 0;
            }
        }
        break;
    default:
        MESSAGE_(222)("unsupported fpk file type version %d", pak->version);
        fpk_err = FPK_ERROR_VERSION;
        return 0;
    }
    return pak;
}

/* Second TU in this unit: VuMath.h copy at 0x8018E134. */
static const char str_SourceFile_VuMathH_nufilepak_2[] = "../nu2api.legogc/numath/ngc/VuMath.h";

static const char str_VuMtxInitRot_NotFullyImplemented_nufilepak_2[] = "VuMtxInitRot NOT fully implemented!";

static const char lbl_8018E180[] = "NuError - %s Line %d : ";

static const char lbl_8018E198[] __attribute__((section(".rodata"))) = "\n";

static const char lbl_8018E19C[] = "NuWarning - %s Line %d : ";

static const char str_NuDebugMsg_Format[] = "NuDebugMsg - %s(%d) :";

extern NuFilePak *NuFilePakLoadKey_(char *name, variptr_t *buffer, variptr_t buffer_end, int align, unsigned char *key,
    int key_size) asm("NuFilePakLoadKey");

NuFilePak *NuFilePakLoad(char *name, variptr_t *buffer, variptr_t buffer_end, int align) {
#ifdef FILEPAK_KEYS
    return NuFilePakLoadKey_(name, buffer, buffer_end, align, 0, 0);
#else
    NuFilePak *pak;
    unsigned char *byte;
    int start;
    int size;
    int sum;
    int expected;
    int left;

    fpk_err = FPK_OK;
    if (align > FILEPAK_MAX_ALIGN) {
        MESSAGE_(118)("alignment granularity exceeds FILEPAK_MAX_ALIGN");
        fpk_err = FPK_ERROR_SIZE;
        return 0;
    }
    if (align < 4) {
        align = 4;
    }
    start = buffer->address - 1;
    start = (start + align) & -align;
    pak = (NuFilePak *)start;
    buffer->address = start;
    size = NuFileLoadBufferVP_(name, buffer, &buffer_end);
    if (size == 0) {
        fpk_err = FPK_ERROR_LOAD;
        return 0;
    }
    if (size != pak->size) {
        MESSAGE_(134)("fpk file Size mismatch - should not be possible");
        fpk_err = FPK_ERROR_SIZE;
        return 0;
    }
    if (pak->version != FILEPAK_PLAIN) {
        if (pak->version == FILEPAK_WITH_SUM) {
            expected = pak->body.sum.checksum;
            sum = FILEPAK_PLAIN;
            left = size;
            pak->body.sum.checksum = 0;
            byte = (unsigned char *)pak;
            do {
                sum += *byte++;
            } while (--left != 0);
            if (expected != sum) {
                MESSAGE_(148)("Checksum failed");
                fpk_err = FPK_ERROR_CHECKSUM;
                return 0;
            }
        } else {
            MESSAGE_(155)("unsupported fpk file type version %d", pak->version);
            fpk_err = FPK_ERROR_VERSION;
            return 0;
        }
    }
    return pak;
#endif
}

s32 NuFilePakGetItemInfo(struct nupakhdr_s* hdr, s32 handle, void** addr, s32* size)
{
    struct nupakitem_s* item;
    lbl_80407AD8 = 0;
    handle -= 1;
    if (handle > -1 && handle < hdr->itemCount) {
        item = GetItems(hdr);
        item = &item[handle];
        if (!item->removed) {
            if (addr != 0) {
                *addr = (void*)((u8*)hdr + item->dataOffset);
            }
            if (size != 0) {
                *size = item->size;
            }
            return 1;
        }
    }
    return 0;
}

s32 fn_800094C4(struct nupakhdr_s* hdr, s32 handle, s32 required)
{
    lbl_80407AD8 = 0;
    handle -= 1;
    if (handle >= 0 && handle < hdr->itemCount) {
        struct nupakitem_s* items = GetItems(hdr);
        items = &items[handle];
        if (!items->removed) {
            items->required = required;
        }
        return 1;
    }
    return 0;
}

extern void NuHeapAllocAlignedNamed(s32 a, s32 b, s32 c, s32 d);
NuFilePak *NuFilePakLoadKey(char *name, variptr_t *buffer, variptr_t buffer_end, int align, unsigned char *key,
    int key_size);

void NuHeapAllocAligned(s32 a, s32 b, s32 c)
{
    NuHeapAllocAlignedNamed(a, b, c, 0);
}

s32 strcasecmp(char*, char*);
void fn_8000759C(void*, void*, s32);

s32 NuFilePakGetItem(struct nupakhdr_s* hdr, char* name)
{
    u32 i;
    struct nupakitem_s* items;
    lbl_80407AD8 = 0;
    items = GetItems(hdr);
    for (i = 0; i < hdr->itemCount; i++) {
        if (strcasecmp((char*)hdr + items[i].nameOffset, name) == 0) {
            if (items[i].removed) return 0;
            return i + 1;
        }
    }
    return 0;
}

s32 NuLightStoreCurrentLights(struct nupakhdr_s* hdr)
{
    struct nupakitem_s* items;
    s32 removed;
    u32 i;
    s32 alignment;
    s32 aligned;
    lbl_80407AD8 = 0;
    items = GetItems(hdr);
    removed = 0;
    for (i = 0; i < hdr->itemCount; i++) {
        if (!items[i].removed) {
            if (items[i].required) {
                if (removed) {
                    if (items[i].alignment) removed &= -items[i].alignment;
                    if (removed) {
                        fn_8000759C((char*)hdr + items[i].dataOffset - removed,
                            (char*)hdr + items[i].dataOffset, items[i].size);
                        items[i].dataOffset -= removed;
                    }
                }
            } else {
                items[i].removed = 1;
                removed += items[i].size;
                alignment = items[i].alignment;
                aligned = removed - 1;
                aligned += alignment;
                removed = aligned & -alignment;
            }
        }
    }
    hdr->size -= removed;
    return removed;
}

#define _STDARG_H
#include "sn/include/va-ppc.h"
typedef __gnuc_va_list va_list;

extern char lbl_802055AC[];
extern char lbl_802059AC[];
extern char* lbl_8040A2C8;
extern s32 lbl_8040A2CC;
extern char lbl_801B0660[];
s32 sprintf(char*, char*, ...);
s32 vsprintf(char*, char*, va_list);
void NuStrCat(char*, char*);
char* strstr(char*, char*);
void fn_800099A0(char*);
void fn_800099D4(char*);
void fn_800099F8(char*);

void fn_80009564(char* fmt, ...)
{
    va_list args;
    sprintf(lbl_802059AC, lbl_8018E180, lbl_8040A2C8, lbl_8040A2CC);
    va_start(args, fmt);
    vsprintf(lbl_802055AC, fmt, args);
    NuStrCat(lbl_802059AC, lbl_802055AC);
    NuStrCat(lbl_802059AC, lbl_8018E198);
    fn_800099A0(lbl_802059AC);
    va_end(args);
}

void fn_8000965C(char* fmt, ...)
{
    va_list args;
    sprintf(lbl_802059AC, lbl_8018E19C, lbl_8040A2C8, lbl_8040A2CC);
    va_start(args, fmt);
    vsprintf(lbl_802055AC, fmt, args);
    NuStrCat(lbl_802055AC, lbl_8018E198);
    fn_800099D4(lbl_802055AC);
    va_end(args);
}

void fn_80009748(char* fmt, ...)
{
    va_list args;
    if (!*lbl_801B0660 || strstr(lbl_8040A2C8, lbl_801B0660)) {
        sprintf(lbl_802059AC, str_NuDebugMsg_Format, lbl_8040A2C8, lbl_8040A2CC);
        va_start(args, fmt);
        vsprintf(lbl_802055AC, fmt, args);
        NuStrCat(lbl_802055AC, lbl_8018E198);
        fn_800099F8(lbl_802055AC);
    }
    va_end(args);
}

void fn_80009858(s32 unused, char* fmt, ...)
{
    va_list args;
    sprintf(lbl_802059AC, str_NuDebugMsg_Format, lbl_8040A2C8, lbl_8040A2CC);
    va_start(args, fmt);
    vsprintf(lbl_802055AC, fmt, args);
    NuStrCat(lbl_802055AC, lbl_8018E198);
    fn_800099F8(lbl_802059AC);
    fn_800099F8(lbl_802055AC);
    va_end(args);
}

void NuHeapFree(struct nufileheap_s* heap, void* data)
{
    struct nufreeblock_s* head = (struct nufreeblock_s*)(heap->base + 16);
    struct nufreeblock_s* block;
    struct nufreeblock_s* next;
    struct nufreeblock_s* prev;
    if (data && (char*)data >= heap->base && (char*)data <= heap->base + heap->size) {
        block = (struct nufreeblock_s*)((char*)data - 12);
        block->size &= 0x7fffffff;
        heap->count--;
        heap->used -= block->size & 0x7fffffff;
        heap->used -= 16;
        if (head->next) head->next->prev = block;
        block->next = head->next;
        block->prev = head;
        head->next = block;
        next = (struct nufreeblock_s*)((char*)block + ((block->size & 0x7fffffff) + 16));
        if (!block_used(next)) {
            unlink_block(next);
            merge_blocks(block, next);
        }
        prev = *(struct nufreeblock_s**)((char*)block - 4);
        if (!block_used(prev)) {
            unlink_block(block);
            merge_blocks(prev, block);
        }
    }
}

s32 NuFileLoadBufferVP(char*, char**, char**);
void (*NuDebugMsgProlog(char*, s32))(char*, ...);
static inline u32 checksum(void* data, s32 size)
{
    u8* bytes = data;
    u32 sum = 0x12345678;
    while (size) {
        size--;
        sum += *bytes++;
    }
    return sum;
}

static inline void decrypt(struct nupakhdr_s* hdr, u32 size, u8* key, s32 keySize)
{
    u8* data = (u8*)(hdr + 1);
    s32 index = 0;
    size -= sizeof(*hdr);
    while (size) {
        size--;
        *data -= key[index++];
        if (index >= keySize) index = 0;
        data++;
    }
    hdr->flags &= ~1;
}

/* Retail .rodata 0x8018E1CE: 2-byte alignment pad to the 4-aligned TU end. */
__asm__(".section \".rodata\"\n.align 2\n");

/* .bss: retail range, address order (tools/bss_promote.py) */
char lbl_802055AC[0x400 / sizeof(char)] __attribute__((section(".bss")));
char lbl_802059AC[0x114 / sizeof(char)] __attribute__((section(".bss")));
