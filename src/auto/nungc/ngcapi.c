#include "types.h"

#define _STDARG_H
#include "sn/include/va-ppc.h"
typedef __gnuc_va_list va_list;

extern void* memset();

extern void* memset(void* p, s32 c, u32 n);

extern s32 lbl_804080F8;

extern u8 lbl_80340588[];

s32 OSGetResetButtonState();
extern s32 lbl_804080F0;
extern s32 lbl_804080F8;
/* .bss: retail range, address order (tools/bss_promote.py) */
u8 lbl_802293E0[0x40 / sizeof(u8)] __attribute__((section(".bss")));
static u8 lbl_80229420[0x60000] __attribute__((section(".bss")));
static u8 lbl_80289420[0x94] __attribute__((section(".bss")));
static u8 lbl_802894B4[0x94] __attribute__((section(".bss")));
static u8 lbl_80289548[0x18] __attribute__((section(".bss")));
extern void OSCreateAlarm(void* alarm);
extern void OSSetPeriodicAlarm(void* alarm, s64 start, s64 period, void (*handler)(void));
void AXFXSetHooks(s32, s32, f32);
void NuRndrFootPrints(s32);
void fn_80025C38(s32, s32, s32, s32, s32, s32);
void fn_800274BC(s32);
void fn_80027564();
extern f32 lbl_80192B78[];
extern s32 lbl_8040A420;
typedef struct nuroom_s {
    s16* instanceIndices;
    u8 unknown4[8];
    s16 instanceCount;
} nuroom_s;
typedef struct nuportalscene_s {
    u8 unknown0[0x188];
    u8* spheres;
    u8* boxes;
    u8 unknown190[0x10];
    struct nuportaldisplay_s* display;
} nuportalscene_s;
typedef struct nuportaldisplay_s {
    u8 unknown0[0x88];
    u8* overrides;
} nuportaldisplay_s;
typedef struct nufrustum_s {
    u8 unknown0[0x80];
    void* planes;
    u8 unknown84[0x18];
    s16 planeCount;
} nufrustum_s;
extern s32 clipTestSphere(void* sphere, nufrustum_s* frustum);
extern s32 clipTestBox(void* first, void* second, void* planes, s32 count);
/* tail of this TU, moved from auto/nungc/ps2dma (retail .rodata has no header copy before it) */
extern s32* lbl_80408120;
void fn_80034A9C(s32, f32);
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
void fn_800385D4(void);

void fn_80037C1C(void)
{
}





void clipRoomAgainstFrustrum(nuportalscene_s* scene, nuroom_s* room, nufrustum_s* frustum)
{
    /* Retail reserves this unused local area. */
    volatile u8 scratch[0x30];
    u32 i;
    u32 instance;
    s32 result;

    for (i = 0; i < (u32)room->instanceCount; i++) {
        instance = room->instanceIndices[i];
        if ((scene->display->overrides[instance >> 3] >> (instance & 7)) & 1) {
            lbl_80340588[instance >> 3] |= 1 << (instance & 7);
        } else if (!((lbl_80340588[instance >> 3] >> (instance & 7)) & 1)) {
            result = clipTestSphere(scene->spheres + instance * 16, frustum);
            switch (result) {
            case 0:
                break;
            case 1:
                lbl_80340588[instance >> 3] |= 1 << (instance & 7);
                break;
            case 2:
                if (clipTestBox(scene->boxes + instance * 32, scene->boxes + instance * 32 + 16,
                                frustum->planes, frustum->planeCount) != 0) {
                    lbl_80340588[instance >> 3] |= 1 << (instance & 7);
                }
                break;
            }
        }
    }
}


void fn_80037D3C(nuroom_s* room)
{
    s32 i;
    s16 instance;

    for (i = 0; i < room->instanceCount; i++) {
        instance = room->instanceIndices[i];
        lbl_80340588[instance >> 3] |= 1 << (s16)(instance % 8);
    }
}

void fn_80037DA8(u8* p)
{
    *(void**)(p + 0x1cc) = lbl_80340588;
}

void fn_80037DB8(void)
{
    memset(lbl_80340588, 0xff, 0x271);
}

void fn_80037DE8(void)
{
    memset(lbl_80340588, 0, 0x271);
}


/* Pool of asm-only fn_80037E1C, fn_80038058 (retail .rodata 0x80192B44..0x80192B78). */
/* Retail .rodata 0x80192AF8..0x80192B44 (stripped/unmatched pool). */
static const u32 unk_80192AF8[19] = {
    0x2E2E2F6E, 0x75326170, 0x692E6C65, 0x676F6763, 0x2F6E756D, 0x6174682F, 0x6E67632F, 0x56754D61,
    0x74682E68, 0, 0x56754D74, 0x78496E69, 0x74526F74, 0x204E4F54, 0x2066756C, 0x6C792069,
    0x6D706C65, 0x6D656E74, 0x65642100,
};

static const char unk_80192B44[] = "stuff\\nintendo";
static const u32 unk_80192B54[10] = { 0, 0x3F800000, 0x3F8CCCCD, 0x437F0000, 0, 0x41E00000, 0, 0x40000000, 0x3C888889, 0 };

void fn_80037FEC(void) {
    s32 temp_r30;

    temp_r30 = lbl_8040A420;
    fn_800274BC(0);
    AXFXSetHooks(0x100, 0, lbl_80192B78[0]);
    fn_80025C38(0x400, 0x64C, 0x2000, 0x10C, -1, temp_r30);
    fn_80027564();
    NuRndrFootPrints(0);
}


void fn_80038538(void)
{
    u32* lowmem;

    OSCreateAlarm(lbl_802293E0);
    lowmem = (u32*)0x80000000;
    OSSetPeriodicAlarm(lbl_802293E0, 0, (lowmem[0xF8 / 4] / 4000) * 40, fn_800385D4);
}

void fn_800385A4(void)
{
    if (lbl_804080F8 == 0) {
        lbl_804080F8 = 4;
    }
}

s32 fn_800385BC(void)
{
    if (lbl_804080F8 == 0) {
        return 0;
    }
    return 1;
}


void fn_800385D4(void) {
    s32 temp_r3;

    if ((s32) lbl_804080F8 == 0) {
        temp_r3 = OSGetResetButtonState();
        if ((temp_r3 == 0) && ((s32) lbl_804080F0 == 1) && ((s32) lbl_804080F8 == 0)) {
            lbl_804080F8 = lbl_804080F0;
        }
        lbl_804080F0 = temp_r3;
    }
}
/* Pool of asm-only fn_80038058, fn_80038210, fn_80038628 (retail .rodata 0x80192B7C..0x80192D4C). */
static const u32 unk_80192B7C[9] = { 0, 0x3F800000, 0x3F8CCCCD, 0x437F0000, 0, 0x41E00000, 0, 0x40000000, 0x3C888889 };
static const char unk_80192BA0[] = "../nu2api.legogc/numath/ngc/VuMath.h";
static const char unk_80192BC8[] = "VuMtxInitRot NOT fully implemented!";
static const u32 unk_80192BEC[11] = { 0x3E800000, 0x40800000, 0x3C888889, 0x3D088889, 0x3D4CCCCD, 0, 0x3CA3D70A, 0x3D23D70A, 0x3D75C28F, 0x3F800000, 0 };
static const char unk_80192C18[] = "../nu2api.legogc/numath/ngc/VuMath.h";
static const char unk_80192C40[] = "VuMtxInitRot NOT fully implemented!";
static const char unk_80192C64[] = "../nu2api.legogc/nu3d/nudlist_gen.h";
static const char unk_80192C88[] = "Display list buffer overflow.";
static const char unk_80192CA8[] = "../nu2api.legogc/nungc/ngc_obj/../ngcapi.c";
static const char unk_80192CD4[] = "MEM: MAX-BUFFER-SIZE  = %u (%fMB)\n";
static const char unk_80192CF8[] = "MEM: HEAP-BUFFER-SIZE = %u (%fMB)\n";
static const char unk_80192D1C[] = "MEM: GAME-BUFFER-SIZE = %u (%fMB)\n";
static const u32 unk_80192D40[3] = { 0x43300000, 0x80000000, 0x3A800000 };

extern void NuDatFileOpenSize(s32, s32, s32);
extern void *fn_80006038(char *, s32, s32);
extern void fn_8000605C(void *);
extern void fn_80016558(u32 *, u32 *);
extern void *fn_800163F4(u32 *, u32 *, s32);
extern void fn_8000AFB8(void);
extern void NuVpInit(void);
extern void fn_80024F0C(u32 *, s32);
extern void fn_8002746C(s32, u32 *, u32 *);
extern void fn_8002BD84(u32 *, u32 *);
extern void fn_80024670(void);
extern void fn_800248CC(void);
extern void fn_8005A338(u32 *, u32 *);
extern void fn_800281EC(void);
extern void NuAnimInit(s32, u32 *, u32 *);
extern void NuSoundInitV(u32 *, u32 *, ...);
extern void fn_800410B8(void);
extern void (*NuErrorProlog(const char *, s32))(const char *, ...);

extern s32 lbl_80407A54;
extern void *lbl_8040AD9C;
extern u8 lbl_802895DC[];

s32 NuInitHardware(u32 *arg0, u32 *arg1, ...) {
    va_list ap;
    u32 bufEnd;
    u32 origEnd = *arg1;
    s32 done = 0;
    s32 datSize = 0;
    char *pakName = NULL;
    void **pad0 = NULL;
    void **pad1 = NULL;
    void **pad2 = NULL;
    void **pad3 = NULL;
    s32 v23 = 0x100000;
    s32 v24 = 0x400;
    void **v25 = NULL;
    s32 v21 = 0;
    s32 v22 = 0;
    s32 v20 = 0;
    s32 v19;
    s32 i;

    va_start(ap, arg1);
    while (!done) {
        switch (va_arg(ap, s32)) {
        case 14:
            (void)va_arg(ap, s32);
            (void)va_arg(ap, s32);
            break;
        case 3:
            (void)va_arg(ap, s32);
            break;
        case 4:
            (void)va_arg(ap, s32);
            break;
        case 1:
            datSize = va_arg(ap, s32);
            break;
        case 2:
            (void)va_arg(ap, s32);
            break;
        case 16:
            pakName = va_arg(ap, char *);
            break;
        case 17:
            (void)va_arg(ap, s32);
            break;
        case 5:
            v23 = va_arg(ap, s32);
            break;
        case 6:
            v25 = va_arg(ap, void **);
            (void)va_arg(ap, s32);
            break;
        case 7:
            v21 = va_arg(ap, s32);
            v22 = va_arg(ap, s32);
            (void)va_arg(ap, s32);
            (void)va_arg(ap, s32);
            break;
        case 27:
            (void)va_arg(ap, s32);
            (void)va_arg(ap, s32);
            break;
        case 10:
            pad0 = va_arg(ap, void **);
            break;
        case 11:
            pad1 = va_arg(ap, void **);
            break;
        case 12:
            (void)va_arg(ap, s32);
            break;
        case 15:
            (void)va_arg(ap, s32);
            break;
        case 18:
            v24 = va_arg(ap, s32);
            break;
        case 19:
            (void)va_arg(ap, s32);
            break;
        case 20:
            (void)va_arg(ap, s32);
            (void)va_arg(ap, s32);
            (void)va_arg(ap, s32);
            (void)va_arg(ap, s32);
            break;
        case 23:
            (void)va_arg(ap, s32);
            break;
        case 29:
            (void)va_arg(ap, s32);
            break;
        case 8:
            v20 = va_arg(ap, s32);
            v19 = va_arg(ap, s32);
            break;
        case 0:
            done = 1;
            break;
        }
    }
    va_end(ap);

    NuDatFileOpenSize(datSize, 0, 0);
    lbl_80407A54 = 0;
    if (pakName != NULL && pakName[0] != 0) {
        fn_8000605C(fn_80006038(pakName, 0, 0));
    }
    bufEnd = origEnd;
    fn_80016558(arg0, &bufEnd);
    bufEnd = origEnd;
    lbl_8040AD9C = fn_800163F4(arg0, &bufEnd, 0);
    fn_8000AFB8();
    NuVpInit();
    fn_80024F0C(arg0, v24);
    bufEnd = origEnd;
    fn_8002746C(v23, arg0, &bufEnd);
    bufEnd = origEnd;
    fn_8002BD84(arg0, &bufEnd);
    fn_80024670();
    fn_800248CC();
    bufEnd = origEnd;
    fn_8005A338(arg0, &bufEnd);
    fn_800281EC();
    bufEnd = origEnd;
    NuAnimInit(0x80, arg0, &bufEnd);
    bufEnd = origEnd;
    NuSoundInitV(arg0, &bufEnd, 0, 1, v21, 2, v22, 3, v20, 4, v19, 0);
    if (pad0 != NULL) {
        *pad0 = lbl_80289420;
    }
    if (pad1 != NULL) {
        *pad1 = lbl_802894B4;
    }
    if (pad2 != NULL) {
        *pad2 = lbl_80289548;
    }
    if (pad3 != NULL) {
        *pad3 = lbl_802895DC;
    }
    if (v25 != NULL) {
        bufEnd = origEnd;
        *v25 = fn_800163F4(arg0, &bufEnd, 0);
    }
    if (*arg0 > origEnd) {
        NuErrorProlog(unk_80192CA8, 0x1EA)("NuInitHardware : Insufficient buffer space");
    }
    for (i = 0; i < 5; i++) {
        fn_800274BC(-1);
        AXFXSetHooks(0xB00, 0x80808080, 1.0f);
        fn_80027564();
        NuRndrFootPrints(0);
    }
    fn_800410B8();
    return 1;
}

/* Pool of asm-only fn_800395E8 (retail .rodata 0x80192D7C..0x80192D9C). */
static const u32 unk_80192D7C[8] = { 0, 0x3F800000, 0x3DCCCCCD, 0x42FE0000, 0, 0x43300000, 0x80000000, 0x3C000000 };

void fn_80039BE0(void)
{
}

void fn_80039BE4(nudmaview_s* view)
{
    memset(view, 0, 0x40);
    view->x = (lbl_8040AD60 - lbl_8040AD4C / 2) * 16;
    view->y = (lbl_8040AD64 - lbl_8040AD50 / 2) * 16;
    view->width = lbl_8040AD4C * 16;
    view->height = lbl_8040AD50 * 16;
    view->zero = 0.0f;
    view->depth = (f32)lbl_80408110;
}
void fn_80039CA4(void)
{
}
void fn_80039CA8(void)
{
}
void fn_80039CAC(void)
{
}
void fn_80039CB0(s32* handle, s32 enabled, s32 amount)
{
    f32 value;
    value = 0.0f;
    if (amount != 0) {
        value = (f32)amount / 255.0f;
    } else if (enabled != 0) {
        value = 255.0f;
    }
    fn_80034A9C(*handle, value);
}
s32 fn_80039D28(void)
{
    return 0;
}
void* NuScratchAlloc32(s32 size)
{
    u32 previous;
    u32 rounded;
    u32 allocation;

    previous = (u32)lbl_80408120;
    rounded = (size + 3) & ~3;
    allocation = (previous + 3) & ~3;
    lbl_80408120 = (s32*)(allocation + rounded);
    *(u32*)(allocation + rounded) = previous;
    lbl_80408120++;
    return (void*)allocation;
}

void NuScratchRelease(void)
{
    lbl_80408120 = (s32*)lbl_80408120[-1];
}

/* Unreferenced trailing alignment word at 0x80192DBC. */
static const u32 unk_80192DBC[1] __attribute__((section(".rodata"))) = { 0 };
