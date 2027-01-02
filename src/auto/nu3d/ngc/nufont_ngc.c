#include "types.h"

#define _STDARG_H
#include "sn/include/va-ppc.h"
typedef __gnuc_va_list va_list;

typedef union {
    void* void_ptr;
    u32 addr;
    u8* u8_ptr;
} VARIPTR;

typedef struct numtx_s {
    f32 m[4][4];
} NUMTX;

typedef struct nucamera_s {
    NUMTX mtx;
    u8 pad[0x28];
} NUCAMERA;

extern NUMTX* NuCameraGetProjectionMtx(void);
extern void NuCameraGet(NUCAMERA* cam);
extern NUMTX lbl_8021F9A4;
extern f32 lbl_80191628[];
extern f32 lbl_8019162C[];
extern f32 lbl_8040AD70;
extern f32 lbl_8040AD74;
extern f32 lbl_8040AD78;
extern f32 lbl_8040AD7C;

void fn_80027DC8(void)
{
    NUCAMERA cam;
    NUMTX* d = &lbl_8021F9A4;
    NUMTX* p = NuCameraGetProjectionMtx();
    s32 row;

    ;
    d->m[0][0] = -p->m[0][0];
    d->m[1][0] = p->m[0][1];
    d->m[2][0] = p->m[0][2];
    d->m[0][1] = -p->m[1][0];
    d->m[1][1] = p->m[1][1];
    d->m[2][1] = p->m[1][2];
    d->m[0][2] = -p->m[2][0];
    d->m[1][2] = p->m[2][1];
    d->m[2][2] = p->m[2][2];
    d->m[2][3] = 0.0f;
    d->m[1][3] = 0.0f;
    d->m[0][3] = 0.0f;
    d->m[3][3] = 1.0f;

    NuCameraGet(&cam);
    lbl_8040AD74 = cam.mtx.m[2][0];
    lbl_8040AD70 = cam.mtx.m[2][1];
    lbl_8040AD78 = cam.mtx.m[2][2];
    lbl_8040AD7C = -(cam.mtx.m[3][0] * cam.mtx.m[2][0] + cam.mtx.m[3][1] * cam.mtx.m[2][1] + cam.mtx.m[3][2] * cam.mtx.m[2][2]);
}

/* Retail .rodata 0x80191630..0x801917F8. fn_80027DC8 emits the leading 0.0f/1.0f. */
static const u32 unk_80191630[114] = {
    0x2E2E2F6E, 0x75326170, 0x692E6C65, 0x676F6763, 0x2F6E756D, 0x6174682F,
    0x6E67632F, 0x56754D61, 0x74682E68, 0x00000000, 0x56754D74, 0x78496E69, 0x74526F74, 0x204E4F54,
    0x2066756C, 0x6C792069, 0x6D706C65, 0x6D656E74, 0x65642100, 0x2E2E2F6E, 0x75326170, 0x692E6C65,
    0x676F6763, 0x2F6E7533, 0x642F6E67, 0x632F6E67, 0x635F6F62, 0x6A2F2E2E, 0x2F6E7566, 0x6F6E745F,
    0x6E67632E, 0x63000000, 0x756E6162, 0x6C652074, 0x6F206372, 0x65617465, 0x206D656D, 0x666F6E74,
    0x00000000, 0x3F800000, 0x43616E20, 0x6F6E6C79, 0x20637265, 0x61746520, 0x666F6E74, 0x73206672,
    0x6F6D2038, 0x20626974, 0x2070616C, 0x65747469, 0x7A656400, 0x4F666620, 0x656E6420, 0x6F66206D,
    0x61702067, 0x75766E6F, 0x72000000, 0x636F756C, 0x64206E6F, 0x7420616C, 0x6C6F6361, 0x74652066,
    0x6F6E7400, 0x636F756C, 0x64206E6F, 0x74206372, 0x65617465, 0x20666F6E, 0x74207465, 0x78747572,
    0x65000000, 0x636F756C, 0x64206E6F, 0x74206372, 0x65617465, 0x20666F6E, 0x74206D61, 0x74657269,
    0x616C0000, 0x00000000, 0x43300000, 0x80000000, 0x3F800000, 0x666F6E74, 0x735C6172, 0x69656C31,
    0x36000000, 0x633A5C70, 0x726F6A65, 0x6374735C, 0x6E753261, 0x70695C6E, 0x75766965, 0x775C666F,
    0x6E74735C, 0x61726965, 0x6C313600, 0x666F6E74, 0x735C6172, 0x69656C33, 0x32000000, 0x25732E63,
    0x6F6C0000, 0x636F6C00, 0x25732E63, 0x66740000, 0x756E6162, 0x6C652074, 0x6F206372, 0x65617465,
    0x20666F6E, 0x74202573, 0x00000000, 0x3F800000,
};

extern s32 fn_8001394C();
extern void fn_80014214(s32 x, s32 y);
extern void NuFntPrintV();

void fn_80027EA4(s32 x, s32 y, s32 align, char* fmt, ...)
{
    va_list args;
    s32 w;
    va_start(args, fmt);
    w = fn_8001394C(fmt, args);
    switch (align) {
    case 0:
        fn_80014214(x, y);
        break;
    case 1:
        fn_80014214(x - w, y);
        break;
    case 2:
        fn_80014214(x - (w >> 1), y);
        break;
    }
    NuFntPrintV(fmt, args);
    va_end(args);
}

struct nufont_mtl_s {
    u8 pad[0xb8];
    u8 b8;
    u8 padb9[4];
    u8 bd;
    u8 be;
    u8 padbf;
    u8 c0;
    u8 padc1[0xf];
    f32 r;     /* 0xd0 */
    f32 g;     /* 0xd4 */
    f32 b;     /* 0xd8 */
    u8 paddc[0x14];
    f32 alpha; /* 0xf0 */
    s32 tid;   /* 0xf4 */
};

typedef struct nufont_s {
    u8 pad[0x18];
    struct nufont_mtl_s* mtl; /* 0x18 */
    u8 pad1c[4];
    u8 map[0x100]; /* 0x20 */
} NUFONT_NGC;

extern char lbl_801917D0[];
extern char lbl_801917D8[];
extern char lbl_8019167C[];
extern f32 lbl_801917F4[];
extern int sprintf(char* s, const char* fmt, ...);
extern int toupper();
extern s32 NuFileLoadBuffer(char* name, void* buf, s32 size);
extern s32 fn_80024DC8(char* name, VARIPTR* buf, VARIPTR* end);
extern struct nufont_mtl_s* fn_80024BF0(s32 n);
extern void fn_80024CD4(struct nufont_mtl_s* mtl);
extern void NuFileWrite(s32 tid);
extern void (*NuDebugMsgProlog(char* file, s32 line))(char* fmt, ...);

NUFONT_NGC* NuFntLoadPtr(char* name, VARIPTR* buf, VARIPTR* end)
{
    char path[0x100];
    VARIPTR texend;
    VARIPTR start = *buf;
    s32 size;
    buf->addr = (buf->addr + 0xf) & ~0xf;
    sprintf(path, lbl_801917D0, name);
    size = NuFileLoadBuffer(path, buf->void_ptr, end->addr - buf->addr);
    if (size > 0) {
        NUFONT_NGC* font = buf->void_ptr;
        s32 tid;
        buf->addr += size;
        texend = *end;
        tid = fn_80024DC8(name, buf, &texend);
        if (tid != 0) {
            font->mtl = fn_80024BF0(1);
            if (font->mtl != NULL) {
                f32 one = lbl_801917F4[0];
                s32 c;
                font->mtl->r = one;
                font->mtl->g = one;
                font->mtl->b = one;
                font->mtl->bd = 2;
                font->mtl->be = 3;
                font->mtl->alpha = one;
                font->mtl->b8 = 1;
                font->mtl->c0 = 1;
                font->mtl->tid = tid;
                fn_80024CD4(font->mtl);
                for (c = 'a'; c <= 'z'; c++) {
                    if (font->map[c] == 0xff) {
                        font->map[c] = font->map[toupper(c)];
                    }
                }
                return font;
            }
            NuFileWrite(tid);
        }
    }
    NuDebugMsgProlog(lbl_8019167C, 0x214)(lbl_801917D8, name);
    *buf = start;
    return NULL;
}

extern s32 lbl_80407BE8;
extern s32 lbl_80407E04;
extern s32 lbl_80407E08;
extern char lbl_8019177C[];
extern char lbl_8019178C[];
extern char lbl_801917B4[];
void fn_800140EC(s32 font);

void fn_80028138(char* path, s32* arg)
{
    s32 local = *arg;

    if (lbl_80407E08 == 0 && lbl_80407BE8 == 0) {
        lbl_80407BE8 = 1;
        lbl_80407E04 = NuFntLoadPtr(lbl_8019177C, path, &local);
        if (lbl_80407E04 == 0) {
            lbl_80407E04 = NuFntLoadPtr(lbl_8019178C, path, &local);
            if (lbl_80407E04 == 0) {
                lbl_80407E04 = NuFntLoadPtr(lbl_801917B4, path, &local);
            }
        }
        fn_800140EC(lbl_80407E04);
    }
}
