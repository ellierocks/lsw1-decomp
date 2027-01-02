#include "types.h"
#include "numath/VuMath.h"

#include "lsw/nu2types.h"
#include "lsw/nuheap.h"

/* Three-word headers plus a four-byte footer give 16 bytes of overhead.
 * The high size bit marks allocation; the footer follows the payload. */
struct nuheap_block_s {
    u32 sizeFlags;
    struct nuheap_block_s* next;
    struct nuheap_block_s* prev;
};

struct nuheap_s {
    struct nuheap_s* base;
    u32 size;
    s32 allocations;
    u32 used;
};

struct nuheap_s* fn_80008A60(u8** cursor, s32 unused, u32 size);
struct nuheap_s* fn_80008A60(u8** cursor, s32 unused, u32 size)
{
    struct nuheap_s* heap;
    struct nuheap_block_s* head;
    struct nuheap_block_s* start;
    struct nuheap_block_s* end;
    struct nuheap_block_s* freeBlock;
    u8* limit;
    if (size > 0x4f) {
        heap = (struct nuheap_s*)*cursor;
        limit = (u8*)heap + size;
        head = (struct nuheap_block_s*)((u8*)heap + 0x10);
        *cursor = limit;
        freeBlock = (struct nuheap_block_s*)((u8*)heap + 0x30);
        head->sizeFlags = 0;
        start = (struct nuheap_block_s*)((u8*)heap + 0x20);
        head->next = freeBlock;
        end = (struct nuheap_block_s*)(limit - 0x10);
        head->prev = 0;
        *(struct nuheap_block_s**)(((head->sizeFlags & 0x7fffffff) + (u32)head) + 12) = head;
        start->sizeFlags = 0x80000000;
        start->next = 0;
        start->prev = 0;
        *(struct nuheap_block_s**)(((start->sizeFlags & 0x7fffffff) + (u32)start) + 12) = start;
        end->sizeFlags = 0x80000000;
        end->next = 0;
        end->prev = 0;
        *(struct nuheap_block_s**)(((end->sizeFlags & 0x7fffffff) + (u32)end) + 12) = end;
        freeBlock->sizeFlags = size - 0x50;
        freeBlock->prev = head;
        freeBlock->next = 0;
        *(struct nuheap_block_s**)(((freeBlock->sizeFlags & 0x7fffffff) + (u32)freeBlock) + 12) = freeBlock;
        heap->size = size;
        heap->used = 0;
        heap->base = heap;
        heap->allocations = 0;
        return heap;
    }
    return 0;
}

void (*NuWarningProlog(char* file, s32 line))();

#define FILE_NAME lbl_8018DFA4
#define WARNING_(line) NuWarningProlog_(FILE_NAME, line)

extern ErrorFunction *NuWarningProlog_(char *file, int line) asm("NuWarningProlog");

static inline void link_block(NuHeapBlock *first, NuHeapBlock *block) {
    if (first->next != 0) {
        first->next->prev = block;
    }
    block->next = first->next;
    block->prev = first;
    first->next = block;
}

static inline void write_end(NuHeapBlock *block) {
    *(NuHeapBlock **)((char *)&block[1] + BLOCK_SIZE(block)) = block;
}

static inline void unlink_block(NuHeapBlock *block) {
    if (block->prev != 0) {
        block->prev->next = block->next;
    }
    if (block->next != 0) {
        block->next->prev = block->prev;
    }
}

static const char lbl_8018DFA4[] = "../nu2api.legogc/nucore/ngc_obj/../nuheap.c";
static const char lbl_8018DFD0[24] = "NuHeap: Out of memory\n";

void *NuHeapAllocAlignedNamed(NuHeap *heap, int size, int alignment, char *name) {
    NuHeapBlock *first = (NuHeapBlock *)(heap->start + BLOCK_EXTRA);
    NuHeapBlock *block;
    NuHeapBlock *new_block;
    int enough;
    int used;
    int wanted;
    int free;
    int free_size;
    int data;
    int shift;
    char *end;

    if (size == 0) {
        return 0;
    }
    used = wanted = size + alignment;
    enough = wanted + BLOCK_EXTRA;

    block = first;
    while (1) {
        if (block == 0) {
            WARNING_(446)(lbl_8018DFD0);
            return 0;
        }
        if (BLOCK_SIZE(block) > enough) {
            break;
        }
        block = block->next;
    }
    unlink_block(block);

    free = BLOCK_SIZE(block) - wanted;
    free -= 8;
    end = (char *)block + (free + 4);
    free_size = free - 8;
    new_block = (NuHeapBlock *)(end + 4);
    if (alignment != 0) {
        data = (int)end + BLOCK_EXTRA;
        shift = (int)end + BLOCK_EXTRA - 1;
        shift += alignment;
        shift &= -alignment;
        shift -= data;
        used = wanted - shift;
        free_size += shift;
        new_block = (NuHeapBlock *)((char *)new_block + shift);
    }

    new_block->size |= BLOCK_USED;
    new_block->size = (new_block->size & BLOCK_USED) | used;
    new_block->next = 0;
    new_block->prev = 0;
    write_end(new_block);
    block->size = free_size;
    block->next = 0;
    block->prev = 0;
    write_end(block);
    link_block(first, block);
    heap->blocks_used++;
    heap->bytes_used += BLOCK_SIZE(new_block) + BLOCK_EXTRA;
    return new_block + 1;
}
