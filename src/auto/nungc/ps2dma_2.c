#include "types.h"

extern s32* lbl_80408120;
typedef struct nudma_s {
    u32 words[4];
} nudma_s;
extern nudma_s* lbl_8040AE08[1];
typedef struct nudmacursor_s {
    u32 address;
} nudmacursor_s;
extern nudmacursor_s fn_80039D74();
extern nudmacursor_s fn_80039DB4();
void fn_80034A9C(s32, f32);
extern void* memset();
extern s32 lbl_80408110;
extern s32 lbl_8040AD4C;
extern s32 lbl_8040AD50;
extern s32 lbl_8040AD60;
extern s32 lbl_8040AD64;
typedef struct nudmaview_s {
    s32 x;
    s32 y;
    s32 width;
    s32 height;
    f32 depth;
    f32 zero;
    u8 unk18[0x28];
} nudmaview_s;
extern char lbl_80192E0C[];
extern char lbl_80192E38[];
extern char lbl_80192E68[];




extern void (*NuErrorProlog(char*, s32))();
extern void (*NuDebugMsgProlog(char*, s32))();

typedef struct nudmapart_s {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
    f32 u;
    f32 v;
    f32 s;
    f32 t;
} nudmapart_s;

/* Retail .rodata 0x80192EA4..0x80192EF0 (stripped/unmatched pool). */
static const u32 unk_80192EA4[19] = {
    0x2E2E2F6E, 0x75326170, 0x692E6C65, 0x676F6763, 0x2F6E756D, 0x6174682F, 0x6E67632F, 0x56754D61,
    0x74682E68, 0, 0x56754D74, 0x78496E69, 0x74526F74, 0x204E4F54, 0x2066756C, 0x6C792069,
    0x6D706C65, 0x6D656E74, 0x65642100,
};

void *fn_80039E78(void *arg0, s32 *arg1)
{
    nudmacursor_s cursor;
    nudmacursor_s out;
    u32 *p;
    nudmapart_s *v;
    s32 i;
    union {
        u64 ull;
        u32 u[2];
        u8 pad[0x40];
    } tag;

    cursor.address = (u32)arg0;
    out = fn_80039D74(cursor, 0, 0x60418000);
    p = (u32 *)out.address;
    tag.ull = 0x8020ULL;
    *p++ = tag.u[0];
    *p++ = tag.u[1];
    *p++ = 0x35353531;
    *p++ = 5;
    v = (nudmapart_s *)p;
    for (i = 0; i < 32; i++) {
        v->x = 1.0f;
        v->y = 2.0f;
        v->z = 3.0f;
        v->u = 4.0f;
        v->v = 5.0f;
        v->s = 6.0f;
        v->w = -1.0f;
        v->t = 128.0f;
        v++;
    }
    p = (u32 *)v;
    *p++ = 0x17000000;
    cursor.address = (u32)p;
    out = fn_80039DB4(cursor);
    p = (u32 *)out.address;
    *arg1 = (u32)p - (u32)arg0;
    return arg0;
}

void *fn_80039FAC(void *arg0, s32 *arg1)
{
    nudmacursor_s cursor;
    nudmacursor_s out;
    u32 *p;
    nudmapart_s *v;
    s32 i;
    union {
        u64 ull;
        u32 u[2];
        u8 pad[0x40];
    } tag;

    cursor.address = (u32)arg0;
    out = fn_80039D74(cursor, 0, 0x60418000);
    p = (u32 *)out.address;
    tag.ull = 0x8020ULL;
    *p++ = tag.u[0];
    *p++ = tag.u[1];
    *p++ = 0x35353531;
    *p++ = 5;
    v = (nudmapart_s *)p;
    for (i = 0; i < 32; i++) {
        v->x = 1.0f;
        v->y = 2.0f;
        v->z = 3.0f;
        v->u = 4.0f;
        v->v = 5.0f;
        v->s = 6.0f;
        v->w = -1.0f;
        v->t = 128.0f;
        v++;
    }
    p = (u32 *)v;
    *p++ = 0x17000000;
    cursor.address = (u32)p;
    out = fn_80039DB4(cursor);
    p = (u32 *)out.address;
    *arg1 = (u32)p - (u32)arg0;
    return arg0;
}

void fn_8003A0E0(s32 list, s32 count)
{
    s32 index;
    nudma_s* packet;
    s32 base;

    index = count - 2;
    packet = *(nudma_s**)(list + count * 4 - 4);
    packet->words[0] = 0x60;
    packet->words[1] = 0;
    if (index >= 0) {
        base = list;
        list = index * 4 + base;
        do {
            packet = *(nudma_s**)list;
            packet->words[0] = 0x20;
            packet->words[1] = *(u32*)(list + 4);
            list -= 4;
        } while (list >= base);
    }
}

u32 fn_8003A134(u32 address, u32* sizeOut)
{
    nudmacursor_s cursor;
    nudmacursor_s out1;
    nudmacursor_s out2;
    nudmacursor_s out3;
    nudmacursor_s out4;
    u32 aligned;
    u32 next;
    u32 end;
    s32 count;

    aligned = (address + 15) & ~15;
    cursor.address = aligned;
    out1 = fn_80039D74(cursor, 0, 0);
    next = aligned + 0x30;
    cursor.address = next;
    out2 = fn_80039DB4(cursor);
    cursor.address = next;
    out3 = fn_80039D74(cursor, 0, 0);
    *(u16*)(aligned + 0x40) = 0x38;
    *(f32*)(aligned + 0x14) = 0.0f;
    *(u16*)(aligned + 0x44) = 0xC8;
    *(u16*)(aligned + 0x42) = 0x48;
    *(u16*)(aligned + 0x46) = 0x48;
    end = aligned + 0x48;
    count = 0x40;
    do {
        end += 0x28;
    } while (--count != 0);
    cursor.address = end;
    out4 = fn_80039DB4(cursor);
    next = out4.address;
    *sizeOut = next - aligned;
    return aligned;
}

/* Retail .rodata 0x80192F34..0x80193040 (stripped/unmatched pool). */
static const u32 unk_80192F34[67] = {
    0x2E2E2F6E, 0x75326170, 0x692E6C65, 0x676F6763, 0x2F6E756D, 0x6174682F, 0x6E67632F, 0x56754D61,
    0x74682E68, 0, 0x56754D74, 0x78496E69, 0x74526F74, 0x204E4F54, 0x2066756C, 0x6C792069,
    0x6D706C65, 0x6D656E74, 0x65642100, 0x2E2E2F6E, 0x75326170, 0x692E6C65, 0x676F6763, 0x2F6E756E,
    0x67632F6E, 0x67635F6F, 0x626A2F2E, 0x2E2F6E75, 0x6E676376, 0x6964656F, 0x2E637070, 0,
    0x54727969, 0x6E672074, 0x6F206164, 0x64206120, 0x56426C61, 0x6E6B2063, 0x616C6C62, 0x61636B20,
    0x74776963, 0x65210000, 0x4E6F7420, 0x696D706C, 0x656D656E, 0x7465642E, 0, 0x2E2E2F6E,
    0x75326170, 0x692E6C65, 0x676F6763, 0x2F6E756D, 0x6174682F, 0x6E67632F, 0x56754D61, 0x74682E68,
    0, 0x56754D74, 0x78496E69, 0x74526F74, 0x204E4F54, 0x2066756C, 0x6C792069, 0x6D706C65,
    0x6D656E74, 0x65642100, 0,
};

