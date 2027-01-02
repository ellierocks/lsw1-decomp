#include "types.h"
#include "numath/VuMath.h"

extern u8 lbl_802B10C0[];
extern s32 OSSendMessage(void* q, s32 m, s32 f);

struct nufmv_ent_s {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    s32 e;
};

extern struct nufmv_ent_s lbl_8034C080[];

extern s32 lbl_8040831C;

extern s32 lbl_80408314;

s32 OSInitMessageQueue(s32 *, s32 *, s32);
extern s32 lbl_802B10E0[];
extern s32 lbl_8036E580[];
extern s32 lbl_8037E580[];
extern volatile s32 lbl_80408310;
extern s32 *lbl_8040A500;
extern s32 *lbl_8040A504;
extern s32 lbl_8040A51C;
extern s32 lbl_8040A520;
extern s32 lbl_8040AE44;
typedef void (*AIDMACallback)(void);
extern AIDMACallback AIRegisterDMACallback(AIDMACallback callback);
s32 AISetDSPSampleRate(s32);
s32 AIStartDMA();
s32 HVQM4PlayerExGetAudioSamples();
void fn_800485EC(void);
extern s32 lbl_80408364;
extern s32 lbl_80408368;
extern AIDMACallback lbl_8040AE48;
extern u32 lbl_8040A560;
extern u32 lbl_8040A564[1];
extern void AXSetVoiceMix(s32 voice, void* mix);
extern s16 lbl_801BA5C0[36];
extern s32 lbl_8040A528;
extern s32 lbl_8040A52C;
extern f32 lbl_804082F8;
extern s32 lbl_80408304;
s32 AIInitDMA(s32, s32);
s32 AISetDSPSampleRate(s32);
s32 AIStartDMA();
s32 HVQM4PlayerExBufvSetBusyFlag(s32, s32);
s32 HVQM4PlayerExCheckExecute(s32);
s32 HVQM4PlayerExClose(s32, s32 *);
s32 HVQM4PlayerExViRetrace(s32);
s32 OSDestroyHeap(s32);
s32 fn_80046068();
s32 fn_8004876C();
s32 fn_8004ACE0(s32);
s32 fn_8004ACF0(s32);
s32 fn_8004BE2C(s32, s32, s32, s32);
extern s32 lbl_8040834C;
extern s32 lbl_80408350;
extern s32 lbl_8040836C;
extern s32 lbl_80408370;
extern s32 lbl_80408374;
extern s32 lbl_8040A53C;
extern s32 lbl_8040A544;
extern s32 lbl_8040A548;
extern s32 lbl_8040A54C;
extern s32 lbl_8040A550;
extern s32 lbl_8040A554;
extern s32 lbl_8040A558;
extern s32 lbl_80408368;
extern s32 lbl_8040A554;
extern s32 lbl_80408364;
extern s32 lbl_80408350;
extern f32 lbl_804082AC;
extern s32 lbl_8040836C;
extern s32 fn_8004ADE0(s32);
extern void HVQM4PlayerExBufaSetFree(s32, s32);
extern s32 HVQM4PlayerExControlCheckNormal(s32);
extern s16 *fn_8004ADAC(s32);
extern u32 fn_8004ADB4(s32);
extern void DCFlushRange(void *, u32);

void fn_80048528(s32 a)
{
    lbl_80408314 = a << 1;
}

void fn_80048534(void)
{
    lbl_8040831C = 0;
}

void fn_80048540(s32* p)
{
    lbl_8034C080[p[6]].a = 0;
    lbl_8034C080[p[6]].c = 0;
}


void fn_8004856C(void)
{
    if (lbl_80408310 == 1 || lbl_80408310 == 3) {
        lbl_801BA5C0[0] = 0;
        lbl_801BA5C0[2] = 0;
        lbl_801BA5C0[20] = 0;
        lbl_801BA5C0[18] = 0;
        if (lbl_8040A528 != 0) {
            AXSetVoiceMix(lbl_8040A528, lbl_801BA5C0);
        }
        if (lbl_8040A52C != 0) {
            AXSetVoiceMix(lbl_8040A52C, lbl_801BA5C0 + 18);
        }
    }
}

s32 (*NuWarningProlog(s32 *, s32))();
inline s32 NuFmvNgc_Alloc(s32 size)
{
    s32 allocation;
    u32 next;

    allocation = (lbl_8040A564[0] + 0x1F) & 0xFFFFFFE0;
    next = allocation + size;
    lbl_8040A564[0] = next;
    if (next > lbl_8040A560) {
        NuWarningProlog((s32 *)"../nu2api.legogc/nufmv/ngc/ngc_obj/../nufmvmtl.c", 0x6B)((s32 *)"NuFmvNgc_Alloc: Buffer not big enough\n");
    }
    return allocation;
}

typedef struct GXTexObj {
    u32 dummy[8];
} GXTexObj;

extern void *memset();
extern void GXInitTexObj(GXTexObj *obj, void *image, u16 width, u16 height, s32 format, s32 wrapS,
                         s32 wrapT, u8 mipmap);
extern void GXInitTexObjLOD(GXTexObj *obj, s32 minFilt, s32 magFilt, f32 minLod, f32 maxLod,
                            f32 lodBias, u8 biasClamp, u8 edgeLod, s32 maxAniso);
extern void GXLoadTexObj(GXTexObj *obj, s32 id);
extern void VIWaitForRetrace(void);
extern s32 HVQM4PlayerExControlExit(s32 player);
extern s32 lbl_8040A534;
extern u16 lbl_8040A54E;
extern u16 lbl_8040A552;

/* .bss: retail range, address order (0x802B1240..0x802B1374) */
GXTexObj lbl_802B1240 __attribute__((section(".bss")));
static u8 lbl_802B1260[0x100] __attribute__((section(".bss")));
static u8 lbl_802B1360[0x14] __attribute__((section(".bss")));

extern s32 NuFileOpen(char *, s32);
extern s32 NuFileRead(s32, void *, s32);
extern void NuFileClose(s32);
extern u32 lbl_8040A55C;
extern void fn_80049A14(void);
extern void fn_80049AFC(void *, s32, s32);
extern s32 OSCreateHeap(void *, void *);
extern s32 OSSetCurrentHeap(s32);
extern s32 fn_8004A6A4(void *, s32, s32, s32, s32, void *, s32, s32 *);
extern void NuMemFree(void *, char *, s32);
extern void *NuMemAlloc(s32, char *, s32);
extern void OSPanic(char *, s32, char *, ...);
extern u32 HVQM4PlayerExGetMicroSecPerFrame(s32);
extern void HVQM4PlayerEx1stFrameFunc(s32, void *, s32);
extern s32 HVQM4PlayerExStart(s32);
extern s32 fn_8004AEB4(s32);
extern s32 lbl_8040A538;

s32 fn_8004876C(void) {
    u8 hdr[0x20];
    s32 err;
    u32 size;
    s32 fp;
    s32 player;
    u32 samples;
    u32 i;

    lbl_80408350 = 0;
    size = lbl_8040A560 - lbl_8040A55C;
    memset((void *)lbl_8040A55C, 0, size);
    DCFlushRange((void *)lbl_8040A55C, size);

    lbl_8040A564[0] = lbl_8040A55C;
    lbl_8040A538 = NuFmvNgc_Alloc(0x4000);
    lbl_8040A53C = OSCreateHeap((void *)lbl_8040A538, (void *)(lbl_8040A538 + 0x4000));
    OSSetCurrentHeap(lbl_8040A53C);

    fp = NuFileOpen((char *)lbl_802B1260, 0);
    if (fp == 0) {
        OSDestroyHeap(lbl_8040A53C);
        return 0;
    }
    NuFileRead(fp, hdr, 0x20);
    NuFileClose(fp);

    player = fn_8004A6A4(lbl_802B1260, 4, 0x12, 0x2000, -1, fn_80049AFC, 0, &err);
    lbl_8040A554 = player;
    if (player == 0) {
        OSDestroyHeap(lbl_8040A53C);
        return 0;
    }

    if (lbl_80408368 != 0) {
        NuMemFree((void *)lbl_80408368, "../nu2api.legogc/nufmv/ngc/ngc_obj/../nufmvmtl.c", 0x92);
        lbl_80408368 = 0;
    }

    samples = ((s32 (*)(s32))HVQM4PlayerExGetAudioSamples)(player);
    if (samples != 0) {
        samples *= HVQM4PlayerExGetMicroSecPerFrame(player);
        samples = (samples / 1000000U) * 4;
        samples = (samples + 0x1F) & ~0x1F;
        lbl_80408370 = samples;
        lbl_80408368 = (s32)NuMemAlloc(samples + 0x20, "../nu2api.legogc/nufmv/ngc/ngc_obj/../nufmvmtl.c", 0xA0);
        if (lbl_80408368 == 0) {
            OSPanic("../nu2api.legogc/nufmv/ngc/ngc_obj/../nufmvmtl.c", 0xA2, "asend_null alloc error !\n");
        }
        lbl_8040836C = (lbl_80408368 + 0x1F) & ~0x1F;
        for (i = 0; i < samples; i++) {
            ((u8 *)lbl_8040836C)[i] = 0;
        }
        DCFlushRange((void *)lbl_8040836C, lbl_80408370);
    }

    HVQM4PlayerEx1stFrameFunc(lbl_8040A554, fn_80049A14, 0);
    HVQM4PlayerExStart(lbl_8040A554);
    fn_8004AEB4(lbl_8040A554);
    return 1;
}

void fn_800485EC(void)
{
    s32 buf;
    if (lbl_80408368 != 0) {
        buf = fn_8004ADE0(lbl_8040A554);
        if (lbl_80408364 != 0) {
            HVQM4PlayerExBufaSetFree(lbl_8040A554, lbl_80408364);
        }
        lbl_80408364 = buf;
        if (buf != 0 && HVQM4PlayerExControlCheckNormal(lbl_8040A554) != 0) {
            f32 vol = lbl_804082AC;
            if ((lbl_80408350 >= 4 && lbl_80408350 <= 6) || lbl_80408350 == 11) {
                vol = 0.0f;
            }
            if (vol < 1.0f) {
                s16 *samples = fn_8004ADAC(lbl_80408364);
                u32 count = fn_8004ADB4(lbl_80408364) >> 1;
                u32 i;
                for (i = 0; i < count; i++) {
                    samples[i] = (s16)(samples[i] * vol);
                }
            }
            DCFlushRange(fn_8004ADAC(lbl_80408364), fn_8004ADB4(lbl_80408364));
            AIInitDMA((s32)fn_8004ADAC(lbl_80408364), fn_8004ADB4(lbl_80408364));
            return;
        }
        if (lbl_80408368 != 0) {
            AIInitDMA(lbl_8040836C, lbl_80408370);
        }
    }
}



void fn_80048998(void)
{
    s32 error;
    s32 reentry;
    s32 frame;
    s32 player;
    s32 finished;
    s32 one;

    reentry = lbl_80408374;
    if (reentry == 0) {
        one = 1;
        lbl_80408374 = one;
        switch (lbl_8040834C) {
        case 0:
            lbl_8040A548 = reentry;
            break;
        case 1:
            if (fn_8004876C() != 0) {
                lbl_8040834C = 2;
            } else {
                goto stop;
            }
            break;
        case 2:
            if (HVQM4PlayerExCheckExecute(lbl_8040A554) == 0) {
                finished = 1;
            } else {
                if (HVQM4PlayerExViRetrace(lbl_8040A554) != 0) {
                    frame = fn_8004ACF0(lbl_8040A554);
                    if (frame != 0) {
                        fn_8004BE2C(fn_8004ACE0(frame), lbl_8040A544, lbl_8040A54C, lbl_8040A550);
                        HVQM4PlayerExBufvSetBusyFlag(frame, 0);
                        lbl_8040A548 = one;
                    }
                }
                finished = 0;
            }
            if (finished != 0) {
                lbl_8040834C = 3;
            }
            break;
        case 3:
            if ((s32) lbl_80408368 != 0) {
                AIInitDMA(lbl_8040836C, lbl_80408370);
                AIStartDMA();
                AIRegisterDMACallback(lbl_8040AE48);
                fn_80046068();
                AISetDSPSampleRate(0);
            }
            player = lbl_8040A554;
            lbl_8040A554 = reentry;
            HVQM4PlayerExClose(player, &error);
            OSDestroyHeap(lbl_8040A53C);
            lbl_80408350 = reentry;
            if ((s32) lbl_8040A558 != 0) {
stop:
                lbl_8040834C = reentry;
            } else {
                lbl_8040834C = one;
            }
            break;
        }
        lbl_80408374 = 0;
    }
}


void fn_80049A10(void)
{
}


s32 (*NuDebugMsgProlog(s32 *, s32))();

void fn_80049A14(void) {
    s32 temp_r3;

    if ((s32) lbl_80408368 != 0) {
        temp_r3 = HVQM4PlayerExGetAudioSamples();
        if ((u32) (temp_r3 + 0xFFFF4456) <= 1U) {
            AISetDSPSampleRate(1);
            goto block_8;
        }
        if (temp_r3 == 0x7D1C) {
            AISetDSPSampleRate(0);
            goto block_8;
        }
        if (temp_r3 == 0) {
            NuDebugMsgProlog((s32 *)"../nu2api.legogc/nufmv/ngc/ngc_obj/../nufmvmtl.c", 0xFD)((s32 *)"no sound data !\n");
            return;
        }
        NuErrorProlog((s32 *)"../nu2api.legogc/nufmv/ngc/ngc_obj/../nufmvmtl.c", 0x100)((s32 *)"audio samples/sec error ! %d\n", temp_r3);
block_8:
        lbl_80408364 = 0;
        lbl_8040AE48 = AIRegisterDMACallback(fn_800485EC);
        fn_800485EC();
        AIStartDMA();
    }
}

struct rmode_48b04_s {
    u32 viTVmode;
    u16 fbWidth;
    u16 efbHeight;
    u8 pad[0x3C - 8];
};

extern s32 (*lbl_80408358)(void);
extern struct rmode_48b04_s lbl_803404D4;
extern f32 lbl_8040835C;
extern f32 lbl_80408360;

void fn_80037188(void);
void fn_80036D50(void);
void fn_800356FC(void);
void fn_800365E8();
void C_MTXOrtho(f32 (*)[4], f32, f32, f32, f32, f32, f32);
void GXSetProjection(f32 (*)[4], s32);
void PSMTXIdentity(f32 (*)[4]);
void GXLoadPosMtxImm(f32 (*)[4], u32);
void GXSetCurrentMtx(u32);
void fn_80031524(void);
void fn_800316D4();
void GXClearVtxDesc(void);
void GXSetVtxDesc(s32, s32);
void GXSetVtxAttrFmt(s32, s32, s32, s32, s32);
void GXBegin(u8, s32, u16);
void fn_80036858(void);
void fn_800340E0(void);

static inline void GXPosition3s16_48b04(s16 x, s16 y, s16 z) {
    volatile s16 *p = (volatile s16 *)0xCC010000;
    p[-0x4000] = x;
    p[-0x4000] = y;
    p[-0x4000] = z;
}

static inline void GXColor4u8_48b04(u8 r, u8 g, u8 b, u8 a) {
    volatile u8 *p = (volatile u8 *)0xCC010000;
    p[-0x8000] = r;
    p[-0x8000] = g;
    p[-0x8000] = b;
    p[-0x8000] = a;
}

static inline void GXTexCoord2s16_48b04(s16 s, s16 t) {
    volatile s16 *p = (volatile s16 *)0xCC010000;
    p[-0x4000] = s;
    p[-0x4000] = t;
}

void fn_80048B04(void **arg0) {
    f32 proj[4][4];
    f32 pos[3][4];
    s16 x[2];
    s16 y[2];

    while (lbl_8040834C != 0) {
        if (lbl_80408358 != NULL) {
            if (lbl_80408358() == 1) {
                HVQM4PlayerExControlExit(lbl_8040A554);
            }
        }
        fn_80037188();
        fn_80036D50();
        fn_800356FC();
        fn_800365E8(0x100, 0);
        if (lbl_8040A548 != 0) {
            C_MTXOrtho(proj, 0.0f, (f32)(u32)lbl_803404D4.efbHeight, 0.0f, (f32)(u32)lbl_803404D4.fbWidth, 0.0f, -1.0f);
            GXSetProjection(proj, 1);
            PSMTXIdentity(pos);
            GXLoadPosMtxImm(pos, 0);
            GXSetCurrentMtx(0);
            fn_80031524();
            fn_800316D4(arg0[0]);
            GXClearVtxDesc();
            GXSetVtxDesc(9, 1);
            GXSetVtxAttrFmt(0, 9, 1, 3, 0);
            GXSetVtxDesc(0xB, 1);
            GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
            GXSetVtxDesc(0xD, 1);
            GXSetVtxAttrFmt(0, 0xD, 1, 2, 0);

            x[0] = (s16)((f32)(s32)lbl_803404D4.fbWidth * (1.0f - lbl_8040835C) * 0.5f);
            x[1] = lbl_803404D4.fbWidth - x[0];
            y[0] = (s16)((f32)(s32)lbl_803404D4.efbHeight * (1.0f - lbl_80408360) * 0.5f);
            y[1] = lbl_803404D4.efbHeight - y[0];

            GXBegin(0x80, 0, 4);
            GXPosition3s16_48b04(x[0], y[0], 0);
            GXColor4u8_48b04(0x7F, 0x7F, 0x7F, 0x7F);
            GXTexCoord2s16_48b04(0, 0);

            GXPosition3s16_48b04(x[1], y[0], 0);
            GXColor4u8_48b04(0x7F, 0x7F, 0x7F, 0x7F);
            GXTexCoord2s16_48b04(1, 0);

            GXPosition3s16_48b04(x[1], y[1], 0);
            GXColor4u8_48b04(0x7F, 0x7F, 0x7F, 0x7F);
            GXTexCoord2s16_48b04(1, 1);

            GXPosition3s16_48b04(x[0], y[1], 0);
            GXColor4u8_48b04(0x7F, 0x7F, 0x7F, 0x7F);
            GXTexCoord2s16_48b04(0, 1);
        }
        fn_80036858();
        fn_800340E0();
    }
}

/* Pool of asm-only fn_8004901C (retail .rodata 0x80194708..0x80194B0C). */
static const char unk_80194708[] = "*** Clearing space for FMV ***\n";
static const char unk_80194728[] = "Transferred %u bytes from %x to ARAM at %x\n";
static const char unk_80194754[] = "Memory checksum = %u\n";
static const char unk_8019476C[] = "*** Restoring space after FMV ***\n";
static const char unk_80194790[] = "Transferred %u bytes to %x from ARAM at %x\n";

extern void fn_80024CD4(void *);
extern char *strcpy(char *, const char *);
extern u32 lbl_8040A540;

typedef struct {
    u8 pad00[0xBB];
    u8 fBB;
    u8 fBC;
    u8 padBD[3];
    u8 fC0;
    u8 padC1[0x2F];
    f32 fF0;
    s32 fF4;
} NuFmvMtl;

extern NuFmvMtl *fn_80024C40(s32, s32);
extern NuFmvMtl *lbl_80408354;

typedef struct {
    NuFmvMtl *mtl;
    f32 f04;
    f32 f08;
    f32 f0C;
    f32 f10;
} NuFmvMtlInfo;

void *fn_80048E48(char *arg0, u32 *arg1, u32 *arg2) {
    char path[256];
    u8 hdr[128];
    char *p;
    s32 fp;
    u32 end;
    u32 base;
    u32 next;
    NuFmvMtlInfo *info;

    p = path;
    end = *arg2;
    while (*arg0 != 0) {
        *p = *arg0;
        if (*arg0 == '\\') {
            *p = '/';
        }
        arg0++;
        p++;
    }
    *p = 0;

    fp = NuFileOpen(path, 0);
    if (fp == 0) {
        strcpy(path, "movies/ntsc/test.h4m");
        fp = NuFileOpen(path, 0);
        if (fp == 0) {
            return NULL;
        }
    }

    strcpy((char *)lbl_802B1260, path);
    NuFileRead(fp, hdr, 0x80);
    lbl_8040A54C = *(u16 *)(hdr + 0x34);
    lbl_8040A550 = *(u16 *)(hdr + 0x36);
    NuFileClose(fp);

    base = *arg1;
    lbl_8040A544 = (base + 0x3F) & ~0x3F;
    lbl_8040A560 = end;
    next = base + 0x40;
    lbl_8040A540 = base;
    lbl_8040A55C = next + lbl_8040A54C * lbl_8040A550 * 4;

    if (lbl_80408354 == NULL) {
        lbl_80408354 = fn_80024C40(1, 10);
        lbl_80408354->fBB = 1;
        lbl_80408354->fBC = 1;
        lbl_80408354->fF0 = 1.0f;
        lbl_80408354->fC0 = 1;
    }
    lbl_80408354->fF4 = -100;
    fn_80024CD4(lbl_80408354);

    info = (NuFmvMtlInfo *)lbl_802B1360;
    info->mtl = lbl_80408354;
    info->f04 = 0.0f;
    info->f08 = 1.0f;
    info->f0C = 0.0f;
    info->f10 = 1.0f;
    lbl_8040834C = 1;
    lbl_8040A558 = 0;
    return info;
}

static const char unk_801947DC[] = "movies\\ntsc\\intro01.h4m";
static const char unk_801947F4[] = "movies\\ntsc\\intro02.h4m";
static const char unk_8019480C[] = "movies\\ntsc\\intro03.h4m";
static const char unk_80194824[] = "movies\\ntsc\\intro04.h4m";
static const char unk_8019483C[] = "movies\\ntsc\\intro05.h4m";
static const char unk_80194854[] = "movies\\ntsc\\intro06.h4m";
static const char unk_8019486C[] = "movies\\ntsc\\intro07.h4m";
static const char unk_80194884[] = "movies\\ntsc\\intro08.h4m";
static const char unk_8019489C[] = "movies\\ntsc\\intro09.h4m";
static const char unk_801948B4[] = "movies\\ntsc\\intro10.h4m";
static const char unk_801948CC[] = "movies\\ntsc\\intro11.h4m";
static const char unk_801948E4[] = "movies\\ntsc\\intro12.h4m";
static const char unk_801948FC[] = "movies\\ntsc\\intro13.h4m";
static const char unk_80194914[] = "movies\\ntsc\\intro14.h4m";
static const char unk_8019492C[] = "movies\\ntsc\\intro15.h4m";
static const char unk_80194944[] = "movies\\ntsc\\midtro09.h4m";
static const char unk_80194960[] = "movies\\ntsc\\outro01.h4m";
static const char unk_80194978[] = "movies\\ntsc\\outro02.h4m";
static const char unk_80194990[] = "movies\\ntsc\\outro03.h4m";
static const char unk_801949A8[] = "movies\\ntsc\\outro04.h4m";
static const char unk_801949C0[] = "movies\\ntsc\\outro05.h4m";
static const char unk_801949D8[] = "movies\\ntsc\\outro06.h4m";
static const char unk_801949F0[] = "movies\\ntsc\\outro07.h4m";
static const char unk_80194A08[] = "movies\\ntsc\\outro08.h4m";
static const char unk_80194A20[] = "movies\\ntsc\\outro09.h4m";
static const char unk_80194A38[] = "movies\\ntsc\\outro10.h4m";
static const char unk_80194A50[] = "movies\\ntsc\\outro11.h4m";
static const char unk_80194A68[] = "movies\\ntsc\\outro12.h4m";
static const char unk_80194A80[] = "movies\\ntsc\\outro13.h4m";
static const char unk_80194A98[] = "movies\\ntsc\\outro14.h4m";
static const char unk_80194AB0[] = "movies\\ntsc\\outro15.h4m";
static const char unk_80194AC8[] = "movies\\ntsc\\wardrobe.h4m";
static const char unk_80194AE4[] = "Failed to create movie mtl %s\n";
static const u32 unk_80194B04[2] __attribute__((section(".rodata"))) = { 0x3F800000, 0x3F19999A };



void fn_80049AFC(void *player, s32 arg1, s32 arg2)
{
    lbl_80408350 = arg2;
}

void fn_80049B04(void)
{
    if (lbl_8040A548 != 0) {
        GXInitTexObj(&lbl_802B1240, (void *)lbl_8040A544, lbl_8040A54E, lbl_8040A552, 6, 0, 0, 0);
    } else {
        memset((void *)lbl_8040A544, 0, 0x400);
        GXInitTexObj(&lbl_802B1240, (void *)lbl_8040A544, 0x10, 0x10, 6, 0, 0, 0);
    }
    GXInitTexObjLOD(&lbl_802B1240, 0, 0, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    GXLoadTexObj(&lbl_802B1240, 0);
}

void fn_80049BD8(void)
{
    lbl_8040A534 = 0;
}

void fn_80049BE4(void)
{
    s32 i;

    lbl_8040A558 = 1;
    if (lbl_8040834C == 1) {
        lbl_8040834C = 0;
        return;
    }
    if (lbl_8040834C == 2) {
        HVQM4PlayerExControlExit(lbl_8040A554);
    }
    while (lbl_8040834C != 0) {
        for (i = 10; i != 0; i--) {
            fn_80048998();
        }
        VIWaitForRetrace();
    }
}
