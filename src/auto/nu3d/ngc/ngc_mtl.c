#include "types.h"

#include "numath/numath.h"

extern void* memset();

extern u32 OSGetTick(void);

struct ngc_mtl_state_s {
    u8 pad0[8];
    s32 f08;
    u8 pad0c[8];
    s32 f14;
    u8 pad18[6];
    u16 cnt1e;
    s32 n20;
    u16 cnt24;
    u16 cnt26;
    u16 cnt28;
    u8 pad2a[2];
    s32 f2c;
    f32 f30;
    f32 f34;
    f32 f38;
    struct nuvec_s v3c;
    struct nuvec_s v48;
    struct nuvec_s v54;
    struct nuvec_s v60;
    struct nuvec_s v6c;
    struct nuvec_s v78;
    f32 f84;
    struct numtx_s m88;
    struct nuvec_s vc8;
    s32 fd4;
    f32 fd8;
    s32 fdc;
    s32 fe0;
    u8 pade4[0xc];
    s32 ff0;
    struct numtx_s projection;
    f32 f134;
    f32 f138;
    f32 f13c;
    f32 f140;
    f32 f144;
    s32 f148;
    s32 f14c;
    f32 f150;
    f32 f154;
    s32 f158;
    s32 f15c;
};

extern struct ngc_mtl_state_s lbl_803127F0;

/* .bss: retail range, address order (tools/bss_promote.py) */
static u8 lbl_8021F9F8[0x30] __attribute__((section(".bss")));
static u8 lbl_8021FA28[0x4] __attribute__((section(".bss")));
/* fn_80030A98 loads one float at a 12-byte stride in this range. */
f32 lbl_8021FA2C[0x17C / sizeof(f32)] __attribute__((section(".bss")));
s32 lbl_8021FBA8[0x20 / sizeof(s32)] __attribute__((section(".bss")));
static u8 lbl_8021FBC8[0x20] __attribute__((section(".bss")));
static u8 lbl_8021FBE8[0x20] __attribute__((section(".bss")));
static u8 lbl_8021FC08[0x38] __attribute__((section(".bss")));
static u8 lbl_8021FC40[0x40] __attribute__((section(".bss")));
static u8 lbl_8021FC80[0x30] __attribute__((section(".bss")));
s32 lbl_8021FCB0[0x1000 / sizeof(s32)] __attribute__((section(".bss")));
s32 lbl_80220CB0[0x24 / sizeof(s32)] __attribute__((section(".bss")));
static u8 lbl_80220CD4[0x24] __attribute__((section(".bss")));
static u8 lbl_80220CF8[0x24] __attribute__((section(".bss")));
s32 lbl_80220D1C[0x24 / sizeof(s32)] __attribute__((section(".bss")));
static u8 lbl_80220D40[0x24] __attribute__((section(".bss")));
static u8 lbl_80220D64[0x24] __attribute__((section(".bss")));
s32 lbl_80220D88[0x24 / sizeof(s32)] __attribute__((section(".bss")));
static u8 lbl_80220DAC[0x24] __attribute__((section(".bss")));
static u8 lbl_80220DD0[0x24] __attribute__((section(".bss")));
s32 lbl_80220DF4[0x24 / sizeof(s32)] __attribute__((section(".bss")));
static u8 lbl_80220E18[0x24] __attribute__((section(".bss")));
static u8 lbl_80220E3C[0x24] __attribute__((section(".bss")));
static u8 lbl_80220E60[0x24] __attribute__((section(".bss")));
s32 lbl_80220E84[0x24 / sizeof(s32)] __attribute__((section(".bss")));
s32 lbl_80220EA8[0x24 / sizeof(s32)] __attribute__((section(".bss")));
static u8 lbl_80220ECC[0x24] __attribute__((section(".bss")));
static u8 lbl_80220EF0[0x24] __attribute__((section(".bss")));
static u8 lbl_80220F14[0xC] __attribute__((section(".bss")));
static u8 lbl_80220F20[0xC] __attribute__((section(".bss")));
static u8 lbl_80220F2C[0xC] __attribute__((section(".bss")));
static u8 lbl_80220F38[0xC] __attribute__((section(".bss")));
static u8 lbl_80220F44[0xC] __attribute__((section(".bss")));
static u8 lbl_80220F50[0x6C] __attribute__((section(".bss")));
s32 lbl_80220FBC[0x1FC / sizeof(s32)] __attribute__((section(".bss")));
s32 lbl_802211B8[0x4 / sizeof(s32)] __attribute__((section(".bss")));
static u8 lbl_802211BC[0x24] __attribute__((section(".bss")));
static u8 lbl_802211E0[0x4000] __attribute__((section(".bss")));
static u8 lbl_802251E0[0x20] __attribute__((section(".bss")));
static u8 lbl_80225200[0x4000] __attribute__((section(".bss")));
static u8 lbl_80229200[0xC] __attribute__((section(".bss")));
static u8 lbl_8022920C[0xC] __attribute__((section(".bss")));
static u8 lbl_80229218[0xC] __attribute__((section(".bss")));
static u8 lbl_80229224[0xC] __attribute__((section(".bss")));
static u8 lbl_80229230[0x20] __attribute__((section(".bss")));
static u8 lbl_80229250[0x20] __attribute__((section(".bss")));
static u8 lbl_80229270[0x20] __attribute__((section(".bss")));
static u8 lbl_80229290[0x30] __attribute__((section(".bss")));

extern s32 lbl_8040A378;

extern s32 lbl_8040A388;

extern s32 lbl_8040A37C;

extern s32 lbl_8040A380;

extern s32 lbl_8040A384;

extern f32 lbl_80407EF0;

extern f32 lbl_801921AC[];

extern f32 lbl_80407EF4;

extern s32 lbl_8040A398;

extern s32 lbl_8040A390;

extern s32* lbl_8040A38C;

extern f32 lbl_80192054[];

extern s32 lbl_8040A3B0;

extern s32 lbl_8040ADB4;

s32 fn_80030E3C();

s32 fn_80034BB8(s32, s32);

extern s32 lbl_80407EFC;

extern s32 lbl_80407F00;

extern s32 lbl_80407F04;

extern s32 lbl_80407F08;

extern s32 lbl_80407F18;

extern s32 lbl_80407F1C;

s32 fn_8002303C();

void fn_8002DE44();

extern s32 lbl_80407CE0;

extern s32 lbl_80407CE4;

extern s32 lbl_80407EE8;

extern s32 lbl_8040ADAC;

s32 fn_80037220();

extern f32 lbl_80192388[];

extern f32 lbl_8019238C[];

extern f32 lbl_80192390[];

extern f32 lbl_80192394[];

extern f32 lbl_80192398[];

extern f32 lbl_8019239C[];

extern f32 lbl_80407F24;

extern f32 lbl_80407F28;

extern f32 lbl_80407F2C;

void OSPanic(void *, int, void *, ...);

extern s32 lbl_80192290[];

extern s32 lbl_801923B4[];

struct numtx_s *NuCameraGetProjectionMtx(void);

void fn_80037A4C(void);

void fn_80027DC8(void);

extern struct numtx_s lbl_8033EA8C;

extern const f32 lbl_80192380[];

extern const f32 lbl_80192384[];

struct ngc_mtl_uv_s {
    u16 flags;
    u8 pad02[0x92];
    f32 u;
    f32 v;
    u8 pad9c[0x5e];
    u8 uMode;
    u8 vMode;
    u8 padfc[8];
    f32 uSpeed;
    f32 vSpeed;
};

typedef struct { u32 words[16]; } NgcLightObj;

typedef struct { u8 r, g, b, a; } NgcColor;

void GXInitLightAttn(NgcLightObj *, f32, f32, f32, f32, f32, f32);

void GXInitLightPos(NgcLightObj *, f32, f32, f32);

void GXInitLightColor(NgcLightObj *, NgcColor);

void GXLoadLightObjImm(NgcLightObj *, s32);

void GXSetChanCtrl(s32, u8, s32, s32, u32, s32, s32);

void GXSetChanAmbColor(s32, NgcColor);

extern void *lbl_8040A3A8;

extern void *lbl_8040ADB0;

struct ngc_lighting_s {
    NgcColor ambient;
    s32 flags;
    struct {
        NgcColor color;
        struct nuvec_s pos;
    } lights[3];
};

struct ngc_channel_s {
    u8 enabled;
    u8 pad01[3];
    s32 source;
};

struct ngc_tev_material_s {
    u16 flags;
    u8 pad02[0x34];
    u8 f36;
    u8 f37;
    u8 pad38[0x20];
    s32 f58, f5c, f60;
    s32 *f64, *f68;
    s32 f6c, f70, f74;
    s32 *f78, *f7c;
};

void GXSetTevKColor(s32, NgcColor);

void fn_800316D4(void *);

extern u8 lbl_8040ADE1[1];

/* Forward declarations for retail .text order */
s32 fn_8002D0FC(void);

s32 fn_8002D9E8(struct nuvec_s *a, struct nuvec_s *b, struct nuvec_s *c, struct nuvec_s *d, struct nuvec_s *e, struct nuvec_s *f);

s32 fn_8002DAD0(f32 *v);

s32 fn_8002DB1C(f32 *v);

void fn_8002DB70(void);

void fn_8002DBA4(void);

void fn_8002DBA8(s32 a, s32 b, s32 c, s32 e, f32 d);

void fn_8002DBE0(void);

void fn_8002DBE4(struct ngc_mtl_state_s *state);

void fn_8002DC2C(void);

void fn_8002DC74(struct ngc_mtl_state_s *state);

void fn_8002DCF8(s32 a);

void fn_8002DD28(s32 a, f32 b, f32 c);

void fn_8002DD60(struct numtx_s *m, struct nuvec_s *v);

void fn_8002DE14(void);

u32 fn_8002DE18(void);

f32 fn_8002DE38(void);

void fn_8002E4D8(void);

void fn_8002E538(void);

void fn_80030A0C(f32 a);

void fn_80030A20(void);

void fn_80030A34(void);

void fn_80030A54(void);

void fn_80030A64(s32* a);

void fn_80030A70(void);

void fn_80032768(void);

void fn_8003294C(void);

void fn_80032958(void *arg0);

void fn_800339C0(f32 dt);

void fn_80033A88(void);

void fn_80033DF0(void);

void fn_80033E94(s32 a);

void fn_80033E9C(s32 a);

void fn_80033EA4(u16 *arg0);

s32 fn_80033F30(s32 value);

s32 fn_8002D0FC(void)
{
    fn_80037A4C();
    lbl_803127F0.f134 = lbl_8033EA8C._00;
    lbl_803127F0.f138 = lbl_8033EA8C._11;
    lbl_803127F0.f13c = lbl_8033EA8C._22;
    lbl_803127F0.f140 = lbl_8033EA8C._23;
    lbl_803127F0.f144 = lbl_8033EA8C._32;
    lbl_803127F0.projection = *NuCameraGetProjectionMtx();
    lbl_803127F0.ff0 = 0;
    lbl_803127F0.n20++;
    lbl_803127F0.cnt26++;
    fn_80027DC8();
    return 1;
}

s32 fn_8002D9E8(struct nuvec_s *a, struct nuvec_s *b, struct nuvec_s *c,
    struct nuvec_s *d, struct nuvec_s *e, struct nuvec_s *f)
{
    lbl_803127F0.v3c = *a;
    lbl_803127F0.v48 = *c;
    lbl_803127F0.v54 = *e;
    lbl_803127F0.v60 = *b;
    lbl_803127F0.v6c = *d;
    lbl_803127F0.v78 = *f;
    lbl_803127F0.f2c = 0;
    lbl_803127F0.n20++;
    lbl_803127F0.cnt24++;
    return 1;
}

s32 fn_8002DAD0(f32 *v)
{
    lbl_803127F0.f30 = v[0];
    lbl_803127F0.f34 = v[1];
    lbl_803127F0.f38 = v[2];
    lbl_803127F0.f2c = 0;
    lbl_803127F0.n20++;
    lbl_803127F0.cnt24++;
    return 1;
}

s32 fn_8002DB1C(f32 *v)
{
    lbl_803127F0.f84 = v[3];
    lbl_803127F0.f30 = v[0];
    lbl_803127F0.f34 = v[1];
    lbl_803127F0.f38 = v[2];
    lbl_803127F0.f2c = 0;
    lbl_803127F0.n20++;
    lbl_803127F0.cnt24++;
    return 0;
}

void fn_8002DB70(void)
{
    memset(&lbl_803127F0, 0, 0x160);
}

void fn_8002DBA4(void)
{
}

void fn_8002DBA8(s32 a, s32 b, s32 c, s32 e, f32 d)
{
    lbl_803127F0.fdc = e;
    lbl_803127F0.fd4 = a;
    lbl_803127F0.fd8 = d;
    lbl_803127F0.f15c = 0;
    lbl_803127F0.n20++;
    lbl_803127F0.cnt1e++;
}

void fn_8002DBE0(void)
{
}

void fn_8002DBE4(struct ngc_mtl_state_s *state)
{
    s32 zero = 0;
    s32 invalid = -1;

    state->fd4 = zero;
    state->fe0 = zero;
    state->f148 = zero;
    state->f2c = zero;
    state->ff0 = zero;
    state->f15c = zero;
    lbl_803127F0.f08 = zero;
    lbl_803127F0.f14 = invalid;
    lbl_803127F0.n20 = invalid;
    lbl_803127F0.cnt24 = invalid;
    lbl_803127F0.cnt26 = invalid;
    lbl_803127F0.cnt28 = invalid;
    lbl_803127F0.cnt1e = invalid;
}

void fn_8002DC2C(void) {
    s32 zero = 0;
    s32 invalid = -1;
    lbl_803127F0.fd4 = zero;
    lbl_803127F0.fe0 = zero;
    lbl_803127F0.f148 = zero;
    lbl_803127F0.f2c = zero;
    lbl_803127F0.ff0 = zero;
    lbl_803127F0.f15c = zero;
    lbl_803127F0.f08 = zero;
    lbl_803127F0.f14 = invalid;
    lbl_803127F0.n20 = invalid;
    lbl_803127F0.cnt24 = invalid;
    lbl_803127F0.cnt26 = invalid;
    lbl_803127F0.cnt28 = invalid;
    lbl_803127F0.cnt1e = invalid;
}

void fn_8002DC74(struct ngc_mtl_state_s *state)
{
    *state = lbl_803127F0;
    state->f148 = 0;
    state->ff0 = 0;
    state->f2c = 0;
    state->f15c = 0;
}

void fn_8002DCF8(s32 a)
{
    lbl_803127F0.f14c = a;
    lbl_803127F0.f148 = 0;
    lbl_803127F0.n20++;
    lbl_803127F0.cnt28++;
}

void fn_8002DD28(s32 a, f32 b, f32 c)
{
    lbl_803127F0.f150 = b;
    lbl_803127F0.f154 = c;
    lbl_803127F0.f158 = a;
    lbl_803127F0.f148 = 0;
    lbl_803127F0.n20++;
    lbl_803127F0.cnt28++;
}

void fn_8002DD60(struct numtx_s *m, struct nuvec_s *v)
{
    lbl_803127F0.m88 = *m;
    lbl_803127F0.vc8 = *v;
    lbl_803127F0.f2c = 0;
    lbl_803127F0.n20++;
    lbl_803127F0.cnt24++;
}

void fn_8002DE14(void)
{
}

u32 fn_8002DE18(void)
{
    return OSGetTick();
}

f32 fn_8002DE38(void)
{
    return lbl_80192054[0];
}

void fn_8002E4D8(void) {
    s32 var_r0;

    if (((s32) lbl_80407EE8 != 0) && ((s32) lbl_80407CE0 != 0)) {
        var_r0 = lbl_8040ADAC;
        if (var_r0 != 0) {
            fn_8002303C(0x80, 0);
            fn_8002DE44();
            goto block_4;
        }
    } else {
block_4:
        var_r0 = 0;
    }
    lbl_80407CE4 = var_r0;
    lbl_80407CE0 = var_r0;
}

void fn_8002E538(void)
{
}

void fn_80030A0C(f32 a)
{
    lbl_80407EF4 = a * lbl_801921AC[0];
}

void fn_80030A20(void)
{
    lbl_80407EF0 = lbl_80407EF0 + lbl_80407EF4;
}

void fn_80030A34(void)
{
    s32 z = 0;
    lbl_8040A378 = -1;
    lbl_8040A37C = z;
    lbl_8040A380 = z;
    lbl_8040A384 = z;
    lbl_8040A388 = z;
}

void fn_80030A54(void)
{
    s32 z = 0;
    lbl_8040A390 = z;
    lbl_8040A398 = z;
}

void fn_80030A64(s32* a)
{
    lbl_8040A38C = a + 1;
}

void fn_80030A70(void)
{
    s32 i;
    for (i = 7; i >= 0; i--) {
        lbl_8021FBA8[i] = 0;
    }
}

/* Retail .rodata 0x80191fc8..0x80192190 (stripped/unmatched pool). */
static const u32 unk_80191FC8[114] = {
    0x40000000, 0x42FE0000, 0, 0x47C35000, 0x437F0000, 0, 0x43300000, 0,
    0x437F0000, 0x3F800000, 0x3F800000, 0x437F0000, 0x43300000, 0, 0x437F0000, 0,
    0x2E2E2F6E, 0x75326170, 0x692E6C65, 0x676F6763, 0x2F6E756D, 0x6174682F, 0x6E67632F, 0x56754D61,
    0x74682E68, 0, 0x56754D74, 0x78496E69, 0x74526F74, 0x204E4F54, 0x2066756C, 0x6C792069,
    0x6D706C65, 0x6D656E74, 0x65642100, 0x3A83126F, 0x2E2E2F6E, 0x75326170, 0x692E6C65, 0x676F6763,
    0x2F6E756D, 0x6174682F, 0x6E67632F, 0x56754D61, 0x74682E68, 0, 0x56754D74, 0x78496E69,
    0x74526F74, 0x204E4F54, 0x2066756C, 0x6C792069, 0x6D706C65, 0x6D656E74, 0x65642100, 0x3D4CCCCD,
    0, 0xBF800000, 0x43300000, 0, 0x43300000, 0x80000000, 0x2E2E2F6E, 0x75326170,
    0x692E6C65, 0x676F6763, 0x2F6E756D, 0x6174682F, 0x6E67632F, 0x56754D61, 0x74682E68, 0,
    0x56754D74, 0x78496E69, 0x74526F74, 0x204E4F54, 0x2066756C, 0x6C792069, 0x6D706C65, 0x6D656E74,
    0x65642100, 0x2E2E2F6E, 0x75326170, 0x692E6C65, 0x676F6763, 0x2F6E7533, 0x642F6E75, 0x646C6973,
    0x745F6765, 0x6E2E6800, 0x44697370, 0x6C617920, 0x6C697374, 0x20627566, 0x66657220, 0x6F766572,
    0x666C6F77, 0x2E000000, 0, 0x3F000000, 0xBF000000, 0x3F800000, 0x534B494E, 0,
    0x44FFE000, 0x44FFE000, 0x43300000, 0x80000000, 0x3B808081, 0x42415400, 0x44FFE000, 0x44FFE000,
    0x3F800000, 0x3F800000,
};

void *NuCameraGetViewMtx(void);
f32 NuSinApprox(s32);
f32 fn_8000C038(void);
void fn_8000E76C(struct numtx_s *, void *);
void NuRandSeed(s32);

void fn_8003083C(s32 arg0, f32 farg0, f32 farg1) {
    struct nuvec_s v;
    struct numtx_s mtx;
    struct nuvec_s scale;
    f32 speed;
    f32 amp;
    s32 i;
    struct nuvec_s *out;
    f32 *py;

    scale.x = 0.5f;
    scale.y = 0.5f;
    scale.z = 0.5f;
    fn_8000E76C(&mtx, NuCameraGetViewMtx());
    NuMtxScale(&mtx, &scale);
    speed = farg1 * *(f32 *)((u8 *)arg0 + 0xDC);
    amp = farg0 * *(f32 *)((u8 *)arg0 + 0xE8);
    mtx._23 = 0.0f;
    mtx._13 = 0.0f;
    mtx._03 = 0.0f;
    NuRandSeed(0x11);

    {
        f32 k0 = 0.4f;
        f32 k_d = 0.8f;
        f32 k1 = 6.284f;
        f32 k2 = 10430.378f;
        (void)k_d;
        out = (struct nuvec_s *)lbl_8021FA28;
        py = &out->y;
        for (i = 0; i < 32; i++) {
            v.x = speed * (fn_8000C038() * k0 + 0.8f) + fn_8000C038() * k1;
            v.x = NuSinApprox((s32)(v.x * k2)) * amp;
            v.y = 0.0f;

            v.z = speed * (fn_8000C038() * k0 + 0.7f) + fn_8000C038() * k1;
            v.z = NuSinApprox((s32)(v.z * k2)) * amp;

            NuVecMtxTransformH(&out[i], &v, &mtx);
            *py = v.x * *(f32 *)((u8 *)arg0 + 0xE8) * 0.5f;
            py += 3;
        }
    }
}

static const u32 unk_801921AC[1] __attribute__((section(".rodata"))) = { 0x3DCCCCCD };

extern void DCFlushRange(void *, u32);

struct ngc_30a98_s {
    u8 pad0[8];
    u16 count;
    u8 padA[6];
    struct nuvec_s **vtx;
    u8 pad14[0x28];
    u8 *idx;
};

void fn_80030A98(u32 *buf, struct ngc_30a98_s *arg1, s32 arg2, struct ngc_30a98_s *arg3)
{
    struct nuvec_s *src;
    struct nuvec_s *out;
    u8 *idx;
    s32 i;

    fn_8003083C(arg2, 0.1f, lbl_80407EF0);
    src = *arg1->vtx;
    *buf = (*buf + 0x1F) & ~0x1F;
    out = (struct nuvec_s *)*buf;
    *buf += arg1->count * sizeof(struct nuvec_s);
    idx = arg1->idx;
    for (i = 0; i < arg1->count; i++) {
        out[i].x = src[i].x;
        out[i].y = src[i].y + lbl_8021FA2C[3 * idx[i]];
        out[i].z = src[i].z;
    }
    DCFlushRange(out, arg1->count * sizeof(struct nuvec_s));
    *arg3->vtx = out;
}

/* Retail .rodata 0x801921b4..0x80192278 (stripped/unmatched pool). */
static const u32 unk_801921B4[49] = {
    0, 0x2E2E2F6E, 0x75326170, 0x692E6C65, 0x676F6763, 0x2F6E756D, 0x6174682F, 0x6E67632F,
    0x56754D61, 0x74682E68, 0, 0x56754D74, 0x78496E69, 0x74526F74, 0x204E4F54, 0x2066756C,
    0x6C792069, 0x6D706C65, 0x6D656E74, 0x65642100, 0x2E2E2F6E, 0x75326170, 0x692E6C65, 0x676F6763,
    0x2F6E7533, 0x642F6E75, 0x646C6973, 0x745F6765, 0x6E2E6800, 0x44697370, 0x6C617920, 0x6C697374,
    0x20627566, 0x66657220, 0x6F766572, 0x666C6F77, 0x2E000000, 0x43300000, 0, 0,
    0x4B7FFFFF, 0x43300000, 0x80000000, 0x3C800000, 0x47800000, 0x3F800000, 0x42FE0000, 0,
    0,
};

void fn_80032768(void) {
    NgcLightObj sp8;
    s32 temp_r0;
    struct ngc_channel_s *temp_r11;

    if ((void *) lbl_8040ADB4 != (void *) lbl_8040A3A8) {
        temp_r0 = ((struct ngc_lighting_s *)lbl_8040ADB4)->flags;
        if (temp_r0 & 7) {
            if (temp_r0 & 1) {
                GXInitLightAttn(&sp8, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f);
                GXInitLightPos(&sp8,
                    ((struct ngc_lighting_s *)lbl_8040ADB4)->lights[0].pos.x,
                    ((struct ngc_lighting_s *)lbl_8040ADB4)->lights[0].pos.y,
                    ((struct ngc_lighting_s *)lbl_8040ADB4)->lights[0].pos.z);
                GXInitLightColor(&sp8, ((struct ngc_lighting_s *)lbl_8040ADB4)->lights[0].color);
                GXLoadLightObjImm(&sp8, 1);
            }
            if (((struct ngc_lighting_s *)lbl_8040ADB4)->flags & 2) {
                GXInitLightAttn(&sp8, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f);
                GXInitLightPos(&sp8,
                    ((struct ngc_lighting_s *)lbl_8040ADB4)->lights[1].pos.x,
                    ((struct ngc_lighting_s *)lbl_8040ADB4)->lights[1].pos.y,
                    ((struct ngc_lighting_s *)lbl_8040ADB4)->lights[1].pos.z);
                GXInitLightColor(&sp8, ((struct ngc_lighting_s *)lbl_8040ADB4)->lights[1].color);
                GXLoadLightObjImm(&sp8, 2);
            }
            if (((struct ngc_lighting_s *)lbl_8040ADB4)->flags & 4) {
                GXInitLightAttn(&sp8, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f);
                GXInitLightPos(&sp8,
                    ((struct ngc_lighting_s *)lbl_8040ADB4)->lights[2].pos.x,
                    ((struct ngc_lighting_s *)lbl_8040ADB4)->lights[2].pos.y,
                    ((struct ngc_lighting_s *)lbl_8040ADB4)->lights[2].pos.z);
                GXInitLightColor(&sp8, ((struct ngc_lighting_s *)lbl_8040ADB4)->lights[2].color);
                GXLoadLightObjImm(&sp8, 4);
            }
        }
        temp_r11 = *(struct ngc_channel_s **)((s8 *)lbl_8040ADB0 + 0x50);
        if (temp_r11->enabled != 0) {
            GXSetChanCtrl(0, 1, 0, temp_r11->source,
                ((struct ngc_lighting_s *)lbl_8040ADB4)->flags, 2, 2);
            GXSetChanAmbColor(4, ((struct ngc_lighting_s *)lbl_8040ADB4)->ambient);
        }
        lbl_8040A3A8 = (void *)lbl_8040ADB4;
    }
}

void fn_8003294C(void) {
    volatile s32 pad[2];
}

void fn_80032958(void *arg0) {
    NgcColor color;
    struct ngc_tev_material_s *mtl;
    s32 *var_r9;
    u16 temp_r8;
    u16 temp_r9;

    /* Retail initializes only alpha; the TEV stage does not consume RGB. */
    color.a = 255;
    if (*(u8 *)arg0 != 0) {
        color.a = (s32)*(f32 *)((s8 *)arg0 + 4);
    }
    if (color.a != lbl_8040ADE1[0]) {
        GXSetTevKColor(0, color);
        lbl_8040ADE1[0] = color.a;
    }
    if ((((struct ngc_tev_material_s *)lbl_8040ADB0)->flags & 0x200) && color.a != 0xFF) {
        ((struct ngc_tev_material_s *)lbl_8040ADB0)->f36 = 1;
        ((struct ngc_tev_material_s *)lbl_8040ADB0)->f37 = 2;
        mtl = lbl_8040ADB0;
        temp_r9 = mtl->flags;
        mtl->f60 = 4;
        mtl->f58 = 0xFF;
        mtl->f5c = 0xFF;
        mtl->f68 = lbl_80220CB0;
        if (!(temp_r9 & 0x1000)) {
            if (temp_r9 & 0x400) {
                var_r9 = lbl_80220DF4;
            } else {
                var_r9 = lbl_80220D88;
            }
            mtl->f64 = var_r9;
        }
        mtl = lbl_8040ADB0;
        temp_r8 = mtl->flags;
        mtl->f74 = 0xFF;
        mtl->f6c = 0;
        mtl->f70 = 0;
        mtl->f7c = lbl_80220D1C;
        if (!(temp_r8 & 0x1000)) {
            if (temp_r8 & 0x400) {
                mtl->f64 = lbl_80220EA8;
            } else {
                mtl->f78 = lbl_80220E84;
            }
        }
        ((struct ngc_tev_material_s *)lbl_8040ADB0)->flags &= 0xFDFF;
        fn_800316D4(lbl_8040ADB0);
    }
}

void fn_800339C0(f32 dt)
{
    s32 count = 128;
    s32 *entry = lbl_80220FBC;
    do {
        struct ngc_mtl_uv_s *mtl = (struct ngc_mtl_uv_s *)*entry++;
        if (mtl != NULL && (mtl->flags & 4)) {
            if (mtl->uMode == 2) {
                mtl->u = mtl->uSpeed * dt + mtl->u;
                if (mtl->u > lbl_80192380[0]) {
                    mtl->u -= lbl_80192380[0];
                }
                if (mtl->u < lbl_80192384[0]) {
                    mtl->u += lbl_80192380[0];
                }
            }
            if (mtl->vMode == 2) {
                mtl->v = mtl->vSpeed * dt + mtl->v;
                if (mtl->v > lbl_80192380[0]) {
                    mtl->v -= lbl_80192380[0];
                }
                if (mtl->v < lbl_80192384[0]) {
                    mtl->v += lbl_80192380[0];
                }
            }
        }
        count--;
    } while (count != 0);
}

void fn_80033A88(void) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f12;
    f32 var_f13;
    u32 temp_r3;

    temp_r3 = fn_80037220();
    switch (temp_r3) {
    case 2:
        var_f13 = lbl_8019238C[0];
        break;
    case 1:
        var_f13 = lbl_80192390[0];
        break;
    case 3:
        var_f13 = lbl_80192388[0];
        break;
    default:
        var_f13 = lbl_80192388[0];
        break;
    }
    if (lbl_80407EF4 != lbl_80192394[0]) {
        temp_f12 = var_f13 * lbl_80192398[0] * lbl_80407F24;
        temp_f0 = lbl_80407F28 + temp_f12;
        lbl_80407F28 = temp_f0;
        if (temp_f0 > lbl_8019239C[0]) {
            lbl_80407F28 = temp_f0 - lbl_8019239C[0];
        }
        if (lbl_80407F28 < lbl_80192394[0]) {
            lbl_80407F28 += lbl_8019239C[0];
        }
        temp_f0_2 = lbl_80407F2C + temp_f12;
        lbl_80407F2C = temp_f0_2;
        if (temp_f0_2 > lbl_8019239C[0]) {
            lbl_80407F2C = temp_f0_2 - lbl_8019239C[0];
        }
        if (lbl_80407F2C < lbl_80192394[0]) {
            lbl_80407F2C += lbl_8019239C[0];
        }
    }
}

void fn_80033DF0(void) {
    s32 temp_r9;

    lbl_80407F00 = 0;
    lbl_80407F08 = 0;
    if ((s32) lbl_80407EFC != 0) {
        if (fn_80034BB8(0, 4) != 0) {
            temp_r9 = lbl_80407F04 - 1;
            lbl_80407F04 = temp_r9;
            if (temp_r9 < 0) {
                lbl_80407F04 = 0;
            }
        }
        if (fn_80034BB8(0, 5) != 0) {
            lbl_80407F04 += 1;
        }
    }
    if ((s32) lbl_80407F1C != (s32) lbl_80407F18) {
        fn_80030E3C();
        lbl_80407F1C = lbl_80407F18;
    }
}

void fn_80033E94(s32 a)
{
    lbl_8040ADB4 = a;
}

void fn_80033E9C(s32 a)
{
    lbl_8040A3B0 = a;
}

void fn_80033EA4(u16 *arg0) {
    s32 *var_r9;
    void *var_r9_2;
    s32 temp_r0;
    s32 var_ctr;
    s32 var_r10;
    s32 var_r11;
    s32 var_r11_2;

    if (*arg0 & 4) {
        var_ctr = 0x80;
        var_r10 = -1;
        var_r9 = lbl_80220FBC;
        var_r11 = 0;
        do {
            temp_r0 = *var_r9;
            var_r9 += 1;
            if (temp_r0 == arg0) {
                var_r10 = var_r11;
            }
            var_r11 += 1;
            var_ctr -= 1;
        } while (var_ctr != 0);
        if (var_r10 != -1) {
            var_r11_2 = var_r10;
            if (var_r11_2 <= 0x7E) {
                var_r9_2 = &(lbl_80220FBC)[var_r11_2];
                do {
                    var_r11_2 += 1;
                    (*(s32 *)((s8 *)(var_r9_2) + (0))) = (*(s32 *)((s8 *)(var_r9_2) + (4)));
                    var_r9_2 += 4;
                } while (var_r11_2 <= 0x7E);
            }
            lbl_802211B8[0] = 0;
        }
    }
}

s32 fn_80033F30(s32 value)
{
    s32 i;
    for (i = 0; i < 0x400; i++) {
        if (lbl_8021FCB0[i] == 0) {
            lbl_8021FCB0[i] = value;
            return i;
        }
    }
    OSPanic(lbl_80192290, 0xB84, lbl_801923B4);
    return -1;
}

/* Asm-only and stripped pools (0x80192280..0x801923E0). */
static const u32 unk_80192280[4] = { 0x43300000, 0x80000000, 0, 0xBF000000 };
static const char unk_80192290[] = "../nu2api.legogc/nu3d/ngc/ngc_obj/../ngc_mtl.c";
static const char unk_801922C0[] = "Not enough space in material for NGCMTL_MTLPACKET structure\nNeed %u. Have %u\n";
static const char unk_80192310[] = "Misaligned texture image data";
static const char unk_80192330[] = "Misaligned texture palette data";
static const char unk_80192350[] = "Invalid alpha mode";
static const u32 unk_80192364[20] = { 0, 0x43300000, 0x80000000, 0xBF000000, 0x42FE0000, 0x437F0000, 0x427C0000, 0x3F800000, 0, 0x3D4CCCCD, 0x3D088889, 0x3C888889, 0, 0x3DCCCCCD, 0x3F800000, 0x43300000, 0x80000000, 0, 0xBF000000, 0x437F0000 };
static const char unk_801923B4[] = "No textures left\n";

struct ngc_gxcolor_s {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
};

void GXBegin(s32, s32, u16);
void GXClearVtxDesc(void);
void GXLoadPosMtxImm(void *, s32);
void GXSetAlphaCompare(s32, s32, s32, s32, s32);
void GXSetBlendMode(s32, s32, s32, s32);
void GXSetChanCtrl(s32, u8, s32, s32, u32, s32, s32);
void GXSetChanMatColor(s32, struct ngc_gxcolor_s);
void GXSetNumTevStages(u8);
void GXSetNumTexGens(u8);
void GXSetProjection(void *, s32);
void GXSetTevOp(s32, s32);
void GXSetTevOrder(s32, s32, s32, s32);
void GXSetVtxAttrFmt(s32, s32, s32, s32, s32);
void GXSetVtxDesc(s32, s32);
void GXSetZCompLoc(s32);
void GXSetZMode(s32, s32, s32);
void fn_80031524(void);
void fn_800316D4(void *);
extern s32 lbl_80407EF8;

static inline void gx_pos3f(f32 x, f32 y, f32 z) {
    volatile f32 *p = (volatile f32 *)0xCC010000;
    p[-0x2000] = x;
    p[-0x2000] = y;
    p[-0x2000] = z;
}

static inline void gx_col4(s8 r, s8 g, s8 b, s8 a) {
    volatile s8 *p = (volatile s8 *)0xCC010000;
    p[-0x8000] = r;
    p[-0x8000] = g;
    p[-0x8000] = b;
    p[-0x8000] = a;
}

static inline void gx_tex2f(f32 u, f32 v) {
    volatile f32 *p = (volatile f32 *)0xCC010000;
    p[-0x2000] = u;
    p[-0x2000] = v;
}

void NuCameraClipTestExtents(void) {
    f32 unused_mtx[3][4];
    struct ngc_gxcolor_s col;
    void *tex;

    (void)unused_mtx;
    if (lbl_80407EFC != 0 && (tex = lbl_80407F08) != NULL) {
        fn_80031524();
        lbl_80407EF8 = 1;
        fn_800316D4(tex);
        lbl_80407EF8 = 0;

        GXSetZMode(0, 7, 0);
        GXSetBlendMode(0, 1, 0, 0xF);
        GXSetAlphaCompare(7, 0, 0, 7, 0);
        GXSetZCompLoc(1);

        col.r = 0xFF;
        col.g = 0xFF;
        col.b = 0xFF;
        col.a = 0xFF;
        GXSetChanCtrl(4, 0, 0, 0, 0, 0, 2);
        GXSetChanMatColor(4, col);

        GXSetTevOrder(0, 0, 0, 4);
        GXSetTevOp(0, 0);
        GXSetNumTexGens(1);
        GXSetNumTevStages(1);

        GXSetProjection(lbl_8021FC40, 1);
        GXLoadPosMtxImm(lbl_8021FC80, 0);
        GXClearVtxDesc();
        GXSetVtxDesc(9, 1);
        GXSetVtxAttrFmt(0, 9, 1, 4, 0);
        GXSetVtxDesc(0xB, 1);
        GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
        GXSetVtxDesc(0xD, 1);
        GXSetVtxAttrFmt(0, 0xD, 1, 4, 0);

        GXBegin(0x80, 0, 4);
        gx_pos3f(0.0f, 50.0f, 0.0f);
        gx_col4(-1, -1, -1, -1);
        gx_tex2f(0.0f, 0.0f);

        gx_pos3f(150.0f, 50.0f, 0.0f);
        gx_col4(-1, -1, -1, -1);
        gx_tex2f(1.0f, 0.0f);

        gx_pos3f(150.0f, 200.0f, 0.0f);
        gx_col4(-1, -1, -1, -1);
        gx_tex2f(1.0f, 1.0f);

        gx_pos3f(0.0f, 200.0f, 0.0f);
        gx_col4(-1, -1, -1, -1);
        gx_tex2f(0.0f, 1.0f);

        fn_80031524();
    }
}

static const u32 unk_801923DC[1] __attribute__((section(".rodata"))) = { 0 };

extern void GXSetZCompLoc(u8);
extern void GXSetZMode(u8, s32, u8);
extern void GXSetAlphaCompare(s32, u8, s32, s32, u8);
extern void GXSetBlendMode(s32, s32, s32, s32);
extern void GXSetChanMatColor(s32, NgcColor);
extern void GXSetFog(s32, f32, f32, f32, f32, NgcColor);
extern void GXSetNumTexGens(u8);
extern void GXSetNumTevStages(u8);
extern void GXSetTevKAlphaSel(s32, s32);
extern void GXSetTevDirect(s32);
extern void GXSetCullMode(s32);

extern u8 lbl_8040ADC4;
extern u8 lbl_8040ADB9;
extern s32 lbl_8040ADBC;
extern u8 lbl_8040ADB8;
extern s32 lbl_8040ADC0;
extern u8 lbl_8040ADC5;
extern s32 lbl_8040ADC8;
extern s32 lbl_8040ADCC;
extern s32 lbl_8040ADD0;
extern s8 lbl_8040ADD4;
extern s32 lbl_8040ADD8;
extern NgcColor lbl_8040A3A4;
extern s32 lbl_8040A3AC;
extern u8 lbl_8040ADDC;
extern s32 lbl_8040A3C0;
extern u8 lbl_8040ADDD;
extern s32 lbl_80340510[3];
extern s32 lbl_8034051C[3];
extern u8 lbl_8040A3B4[1];
extern u8 lbl_8040A3B5[1];
extern u8 lbl_8040A3B6[1];
extern s32 lbl_8040A3A0;

void fn_80031524(void)
{
    NgcColor white;

    white.r = 0xFF;
    white.g = 0xFF;
    white.b = 0xFF;
    white.a = 0xFF;

    lbl_8040ADC4 = 1;
    lbl_8040ADB0 = NULL;
    GXSetZCompLoc(1);

    lbl_8040ADB9 = 0;
    lbl_8040ADBC = 7;
    lbl_8040ADB8 = 0;
    GXSetZMode(0, 7, 0);

    lbl_8040ADC0 = 7;
    lbl_8040ADC5 = 0;
    GXSetAlphaCompare(7, 0, 0, 7, 0);

    lbl_8040ADCC = 4;
    lbl_8040ADC8 = 5;
    lbl_8040ADD0 = 1;
    GXSetBlendMode(1, 4, 5, 0);

    lbl_8040ADD4 = -1;
    lbl_8040ADB4 = 0;
    lbl_8040A3A8 = NULL;
    lbl_8040ADD8 = 0;
    GXSetChanMatColor(4, white);

    lbl_8040A3A4 = white;
    lbl_8040A3B0 = 0;
    lbl_8040A3AC = 0;
    GXSetFog(0, 0.0f, 0.0f, 0.0f, 0.0f, white);

    lbl_8040A3C0 = 0;
    lbl_8040ADDD = 1;
    lbl_8040ADDC = 1;
    GXSetNumTexGens(1);
    GXSetNumTevStages(lbl_8040ADDC);

    GXSetTevKColor(0, white);
    lbl_8040ADE1[0] = white.a;
    GXSetTevKAlphaSel(0, 0x1C);

    lbl_80340510[0] = 0;
    lbl_8034051C[0] = 0;
    lbl_80340510[1] = 0;
    lbl_8034051C[1] = 0;
    lbl_80340510[2] = 0;
    lbl_8034051C[2] = 0;

    GXSetTevDirect(0);
    GXSetTevDirect(1);
    GXSetTevDirect(2);

    lbl_8040A3B4[0] = 0;
    lbl_8040A3B5[0] = 0;
    lbl_8040A3B6[0] = 0;
    GXSetCullMode(0);
    lbl_8040A3A0 = 0;
}
