#include "types.h"

extern f32 lbl_80407CBC;

extern f32 lbl_80407CC4;

typedef union { void* void_ptr; u32 addr; u8* u8_ptr; } VARIPTR;
extern u8 lbl_8020D8F4[0x1000];
extern VARIPTR lbl_8040A324;
extern VARIPTR lbl_8040A328;
extern VARIPTR lbl_8040A32C;
typedef struct { f32 x, y, z; } NUVEC;
typedef struct { NUVEC center; f32 radius; } NUPORTALSPHERE;
typedef struct { f32 x, y, z, d; } NUPLANE;
typedef struct NUFRUSTRUM {
    f32 transposed_planes[32]; /* 0x00 */
    NUPLANE* planes;           /* 0x80 */
    NUVEC minimum;
    NUVEC maximum;
    s16 plane_count;           /* 0x9c */
    s16 room_id;               /* 0x9e */
} NUFRUSTRUM;
typedef struct nuportal_s {
    NUPLANE plane;     /* 0x00 */
    NUVEC* vertices;   /* 0x10 */
    s16 vertex_count;  /* 0x14 */
    s16 front_room;    /* 0x16 */
    s16 back_room;     /* 0x18 */
    u8 pad1a[6];
} NUPORTAL;
typedef struct nuroom_s {
    u8 pad00[8];
    s16* portalIndices;
    u8 pad0c[3];
    u8 portalCount;
    u32 flags;
    u8 priority;       /* 0x14 */
    u8 pad15[3];
} NUROOM;
typedef struct nuportalinfo_s {
    s32 max_portals;      /* 0x00 */
    NUPORTAL* portals;
    s32 numRooms;
    NUROOM* rooms;        /* 0x0c */
    u8 pad10[0x20];
    NUFRUSTRUM* frusta[16]; /* 0x30 */
    s32 num_frusta;       /* 0x70 */
    s32 camera_room;      /* 0x74 */
    s32 depth;
} NUPORTALINFO;
typedef struct nugscn_s {
    u8 pad[0x88];
    NUPORTALINFO portal;
    u8 pad104[0x7c];
    s32 sphereCount;
    s32 portalInstanceCount;
    NUPORTALSPHERE* spheres;
} NUGSCN;
extern NUVEC lbl_8020D8E8;
extern s32 clipTestSphere(NUPORTALSPHERE* sphere, NUFRUSTRUM* frustum);
typedef struct vufntchar_s { f32 x; f32 y; f32 width; } VUFNTCHAR;
typedef struct vufnt_s {
    u8 filler0[6];
    u16 flags;
    s32 size;
    s32 glyph_count;
    s32 unicode_count;
    f32 height;      /* 0x14 */
    f32 baseline;
    f32 space_width;
    s32 mode;
    f32 ic_gap;      /* 0x24 */
    void* legacy_font;
    f32* x_scale;    /* 0x2c */
    f32* y_scale;    /* 0x30 */
    VUFNTCHAR* glyphs; /* 0x34 */
} VUFNT;
extern f32 lbl_80407CB8;
extern f32 lbl_80407CA8;
extern f32 lbl_80407CAC;
extern f32 lbl_80407CB0;
extern f32 lbl_80407CB4;
extern s32 lbl_80407CC0;
extern s32 lbl_8040AD20;
extern s32 lbl_8040AD24;
extern s32 lbl_8040AD4C;
extern s32 lbl_8040AD50;
typedef struct { f32 m[4][4]; } NUMTX;
extern NUMTX lbl_8020D818;
extern NUMTX lbl_8020D858;
extern NUMTX lbl_8020D898;
extern NUPLANE lbl_803145D0;
extern NUVEC lbl_801B0ED8;
extern NUVEC lbl_801B0EE4;
extern void NuCameraGetClipMtx(NUMTX*, s32);
extern void fn_8000D4DC(NUMTX*, NUMTX*);
extern f32 NuVecMtxTransformH(NUVEC*, NUVEC*, NUMTX*);
extern void NuVecMax(NUVEC*, NUVEC*, NUVEC*);
extern void NuVecMin(NUVEC*, NUVEC*, NUVEC*);
extern void NuVecSub(NUVEC*, NUVEC*, NUVEC*);
extern void NuVecCross(NUVEC*, NUVEC*, NUVEC*);
extern f32 NuVecNorm(NUVEC*, NUVEC*);
extern NUFRUSTRUM* NuFrustrumAllocate(s16);
extern void transposeClipPlanes(NUFRUSTRUM*);
extern void drawClippedPortal(NUPORTAL*, NUROOM*, NUVEC*, NUVEC*, s32);
extern NUFRUSTRUM* buildFrustrum(NUVEC*, NUVEC*, s16);
static inline void computePortalExtents(NUPORTAL* portal, NUVEC* maximum, NUVEC* minimum)
{
    NUVEC point;
    s32 i;
    NuCameraGetClipMtx(&lbl_8020D818, 0);
    fn_8000D4DC(&lbl_8020D858, &lbl_8020D818);
    NuVecMtxTransformH(maximum, portal->vertices, &lbl_8020D818);
    *minimum = *maximum;
    for (i = 1; i < portal->vertex_count; i++) {
        NuVecMtxTransformH(&point, &portal->vertices[i], &lbl_8020D818);
        NuVecMax(maximum, maximum, &point);
        NuVecMin(minimum, minimum, &point);
    }
    NuVecMin(maximum, maximum, &lbl_801B0ED8);
    NuVecMax(maximum, maximum, &lbl_801B0EE4);
    NuVecMin(minimum, minimum, &lbl_801B0ED8);
    NuVecMax(minimum, minimum, &lbl_801B0EE4);
}
static inline s32 clipPortalExtents(NUVEC* minimum, NUVEC* maximum, NUVEC* clip_min, NUVEC* clip_max)
{
    if (maximum->x <= clip_min->x || maximum->y <= clip_min->y || minimum->x >= clip_max->x || minimum->y >= clip_max->y) {
        return 0;
    } else {
        if (minimum->x > clip_min->x) minimum->x = minimum->x;
        else minimum->x = clip_min->x;
        if (!(minimum->y > clip_min->y)) minimum->y = clip_min->y;
        if (!(maximum->x < clip_max->x)) maximum->x = clip_max->x;
        if (!(maximum->y < clip_max->y)) maximum->y = clip_max->y;
        return 1;
    }
}
extern s16 lbl_8040A31C;
extern void fn_80037D3C(NUROOM*, NUGSCN*);
extern void clipRoomAgainstFrustrum(NUGSCN*, NUROOM*, NUFRUSTRUM*);
extern void drawPortal(NUPORTAL*, NUROOM*, s32);
extern void fn_80037DA8(void);
extern void fn_80037DB8(NUGSCN*);
extern void fn_80037DE8();
extern void* NuCameraGetMtx(void);
extern NUMTX* NuCameraGetViewMtx(void);
extern s16 NuPortalWhichRoom(NUGSCN*, NUVEC*);
extern void drawViewFrustrum(void);
extern void fn_80027BE0(NUPORTALSPHERE*, s32, f32, f32);
extern NUVEC* lbl_80407CA4;
extern s32 lbl_80407C94;
extern s32 lbl_80407C98;
extern void* lbl_8040A320;
extern s32* lbl_8040A330;
extern NUFRUSTRUM** lbl_8040A334;
extern NUVEC lbl_80313298;
extern NUPLANE lbl_8020D8D8;


/* Retail .rodata 0x80190A50..0x80190A9C (stripped/unmatched pool). */
static const u32 unk_80190A50[19] = {
    0x2E2E2F6E, 0x75326170, 0x692E6C65, 0x676F6763, 0x2F6E756D, 0x6174682F, 0x6E67632F, 0x56754D61,
    0x74682E68, 0, 0x56754D74, 0x78496E69, 0x74526F74, 0x204E4F54, 0x2066756C, 0x6C792069,
    0x6D706C65, 0x6D656E74, 0x65642100,
};

s32 NuQFntSetCoordinateSystem(u32 mode)
{
    s32 old = lbl_80407CC0;
    lbl_80407CC0 = mode;
    switch (mode) {
    case 0:
    default:
        lbl_80407CA8 = 0.0625f / lbl_8040AD20;
        lbl_80407CAC = 0.125f / lbl_8040AD24;
        lbl_80407CB0 = 1.0f;
        lbl_80407CB4 = 1.0f;
        lbl_80407CB8 = 16.0f;
        lbl_80407CBC = 4.0f;
        break;
    case 2:
        lbl_80407CA8 = 1.0f / lbl_8040AD20;
        lbl_80407CAC = 0.5f / lbl_8040AD24;
        lbl_80407CB0 = 1.0f;
        lbl_80407CB4 = 1.0f;
        lbl_80407CB8 = 1.0f;
        lbl_80407CBC = 1.0f;
        break;
    case 3:
        lbl_80407CA8 = 0.5f;
        lbl_80407CAC = -0.5f;
        lbl_80407CB0 = 0.0f;
        lbl_80407CB4 = 0.0f;
        lbl_80407CB8 = 2.0f / lbl_8040AD4C;
        lbl_80407CBC = -2.0f / lbl_8040AD50;
        break;
    case 4:
        lbl_80407CB8 = 1.0f;
        lbl_80407CBC = -1.0f;
        break;
    }
    return old;
}
void *NuErrorProlog(const char *, s32);
void fn_8002C9E4(void *, VUFNT *, f32, f32);
void fn_8002CAC8(void *, VUFNT *, f32, f32, f32);
void fn_8002CB54(void *, VUFNT *, s32);
void fn_8002CB60(void *, VUFNT *, u16 *, s32);
void fn_8002CD0C(VUFNT *, void *);

static inline f32 NuQFntGetWidth_inline(VUFNT *font, u16 *text)
{
    f32 scale = *font->x_scale;
    f32 width = 0.0f;
    while (*text != 0) {
        u16 c = *text++;
        f32 w = font->glyphs[c].width;
        if (c == 0x20 && lbl_80407CC4 != 0.0f) {
            w = lbl_80407CC4;
        }
        width += (w + font->ic_gap) * scale;
    }
    return width * lbl_80407CB8;
}

f32 fn_8001FD98(void *a, VUFNT *font, u16 *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 maxWidth, f32 lineSpacing, s32 color, void *mtx)
{
    u16 wordbuf[256];
    u16 spaceStr[2] = { 0x20 };
    f32 savedSpace = lbl_80407CC4;
    f32 savedGap = font->ic_gap;
    f32 spaceW;
    f32 spacePixW;
    f32 lineH;
    s32 lineCount;

    spaceW = savedSpace;
    if (savedSpace == 0.0f) {
        spaceW = font->space_width;
    }

    fn_8002CB54(a, font, color);
    fn_8002C9E4(a, font, sx, sy);
    lbl_80407CC4 = spaceW;
    spacePixW = NuQFntGetWidth_inline(font, spaceStr);
    lineCount = 0;

    if (mtx != NULL) {
        fn_8002CD0C(font, mtx);
    }

    lineH = *font->y_scale * font->height * lbl_80407CBC;

    do {
        f32 lineW = 0.0f;
        s32 wordCount = 0;
        s32 extraSpaces = 0;
        u16 *lineStart = text;
        u16 *wordStart;
        s32 outLen;

        font->ic_gap = savedGap;
        fn_8002C9E4(a, font, sx, sy);

        do {
            s32 wordLen;
            s32 wordSpaces;
            f32 wordW;

            wordStart = text;
            wordLen = 0;
            wordSpaces = 0;
            while (*text != 0 && (*text != 0x20 || text[1] == 0x21 || text[1] == 0x3F || text[1] == 0x2E || text[1] == 0x2C)) {
                if (*text == 0x20) {
                    wordSpaces++;
                } else {
                    wordbuf[wordLen] = *text;
                    wordbuf[wordLen + 1] = 0;
                    if (NuQFntGetWidth_inline(font, wordbuf) > maxWidth) {
                        wordbuf[wordLen] = 0;
                        break;
                    }
                    wordLen++;
                }
                text++;
            }

            if (wordLen > 0x100) {
                ((void (*)(const char *, ...))NuErrorProlog("../nu2api.legogc/nu3d/ngc_obj/../nuqfnt.c", 0x17A))("Wordbuff overflow");
            }

            while (*text == 0x20) {
                text++;
            }

            wordbuf[wordLen] = 0;
            wordW = NuQFntGetWidth_inline(font, wordbuf);

            if (wordCount == 0 || lineW + wordW + spacePixW * (f32)(wordCount + extraSpaces + wordSpaces) <= maxWidth) {
                lineW += wordW;
                extraSpaces += wordSpaces;
                wordCount++;
            } else {
                text = wordStart;
                goto line_done;
            }
        } while (*text != 0);
        wordStart = text;

line_done:
        do {
            if (wordStart - lineStart > 0x100) {
                ((void (*)(const char *, ...))NuErrorProlog("../nu2api.legogc/nu3d/ngc_obj/../nuqfnt.c", 0x192))("Wordbuff overflow");
            }
        } while (0);

        outLen = 0;
        while (lineStart < wordStart) {
            u16 ch = *lineStart;
            if (ch == 0x20) {
                wordbuf[outLen++] = ch;
                lineStart++;
                while (*lineStart == 0x20) {
                    lineStart++;
                }
            } else {
                wordbuf[outLen++] = ch;
                lineStart++;
            }
        }
        wordbuf[outLen] = 0;

        if (wordCount == 1 && *text != 0) {
            fn_8002C9E4(a, font, sx * (maxWidth / lineW), sy);
        }

        if (*text == 0 || wordCount == 1) {
            lbl_80407CC4 = spaceW;
        } else {
            s32 gaps = (wordCount + extraSpaces) - 1;
            lbl_80407CC4 = (spaceW * (maxWidth - lineW)) / (spacePixW * (f32)(gaps < 0 ? 0 : gaps));
        }

        fn_8002CAC8(a, font, x, y + (f32)lineCount * lineH * lineSpacing, z);
        if (mtx != NULL) {
            fn_8002CB60(a, font, wordbuf, 2);
        } else {
            fn_8002CB60(a, font, wordbuf, 0);
        }
        lineCount++;
    } while (*text != 0);

    lbl_80407CC4 = savedSpace;
    font->ic_gap = savedGap;
    return (f32)lineCount * lineH * lineSpacing;
}

/* Retail .rodata 0x80190B20..0x80190B28 (alignment padding after int-to-float double). */
static const u32 unk_80190B20[2] __attribute__((section(".rodata"))) = { 0, 0 };

void fn_800203A4(f32 a)
{
    lbl_80407CC4 = a;
}

f32 NuQFntHeight(u8* p)
{
    return **(f32**)(p + 0x30) * *(f32*)(p + 0x14) * lbl_80407CBC;
}





f32 NuQFntPrintLen(VUFNT* font, u16* text)
{
    f32 scale = *font->x_scale;
    f32 width = 0.0f;
    while (*text != 0) {
        u16 c = *text++;
        f32 w = font->glyphs[c].width;
        if (c == 0x20 && lbl_80407CC4 != 0.0f) {
            w = lbl_80407CC4;
        }
        width += (w + font->ic_gap) * scale;
    }
    return width * lbl_80407CB8;
}

f32 fn_8002043C(VUFNT *font, u16 *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 maxWidth, f32 lineSpacing, s32 color, void *mtx)
{
    return fn_8001FD98(NULL, font, text, x, y, z, sx, sy, maxWidth, lineSpacing, color, mtx);
}

/* Unreferenced trailing alignment word at 0x80190B2C. */
static const u32 unk_80190B2C[1] __attribute__((section(".rodata"))) = { 0 };
