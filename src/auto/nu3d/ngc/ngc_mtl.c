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
static void *lbl_8021FBC8[8] __attribute__((section(".bss")));
static s32 lbl_8021FBE8[8] __attribute__((section(".bss")));
static void *lbl_8021FC08[14] __attribute__((section(".bss")));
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

/* Retail .rodata 0x80191fc8..0x80192160 (stripped/unmatched pool). */
static const u32 unk_80191FC8[102] = {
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
    0x666C6F77, 0x2E000000, 0, 0x3F000000, 0xBF000000, 0x3F800000,
};

extern void DCFlushRange(void *, u32);
extern void *lbl_8040AD9C;
extern void fn_80016660(void *, u32, const char *);
extern u32 fn_800166C4(void *, u32);

struct ngc_s16vec_s {
    s16 x;
    s16 y;
    s16 z;
};

struct ngc_skin_w_s {
    u16 idx;
    u8 weight;
    u8 pad;
};

struct ngc_skin_bone_s {
    u16 unk0;
    u16 mtxIdx;
    u32 count;
    struct ngc_skin_w_s *weights;
};

struct ngc_skin_geom_s {
    u8 pad0[8];
    u16 vtxCount;
    u8 padA[6];
    struct ngc_s16vec_s **vtx;
    u8 pad14[0xC];
    void *mtxOut;
    u8 pad24[8];
    u16 boneCount;
    u8 pad2E[2];
    struct ngc_skin_bone_s *bones;
    u8 pad34[4];
    u16 rigidCount;
    u8 pad3A[2];
    u16 *rigidIndices;
    u16 maxMtxIdx;
};

static inline s32 find_skin_cache(s32 key)
{
    s32 i;
    for (i = 0; i < 8; i++) {
        if (lbl_8021FBA8[i] == key) {
            return i;
        }
    }
    return -1;
}

void fn_8002F220(u32 *buf, struct ngc_skin_geom_s *arg1, struct numtx_s *mtxs, struct ngc_skin_geom_s *arg3)
{
    struct ngc_s16vec_s *src;
    struct ngc_s16vec_s *out;
    u32 i;
    u32 j;
    u16 idx;

    i = find_skin_cache((s32)*arg1->vtx);
    if (i != -1) {
        *arg3->vtx = lbl_8021FBC8[i];
        arg3->mtxOut = lbl_8021FC08[i];
        return;
    }

    fn_80016660(lbl_8040AD9C, 3, "SKIN");
    src = *arg1->vtx;
    *buf = (*buf + 0x1F) & ~0x1F;
    out = (struct ngc_s16vec_s *)*buf;
    *buf += arg1->vtxCount * sizeof(struct ngc_s16vec_s);
    memset(out, 0, arg1->vtxCount * sizeof(struct ngc_s16vec_s));

    for (i = 0; i < arg1->boneCount; i++) {
        struct ngc_skin_bone_s *bone = &arg1->bones[i];
        if (bone->count != 0) {
            struct numtx_s *m = &mtxs[bone->mtxIdx];
            s32 m00 = (s32)(m->_00 * 2047.0f);
            s32 m01 = (s32)(m->_01 * 2047.0f);
            s32 m02 = (s32)(m->_02 * 2047.0f);
            s32 m10 = (s32)(m->_10 * 2047.0f);
            s32 m11 = (s32)(m->_11 * 2047.0f);
            s32 m12 = (s32)(m->_12 * 2047.0f);
            s32 m20 = (s32)(m->_20 * 2047.0f);
            s32 m21 = (s32)(m->_21 * 2047.0f);
            s32 m22 = (s32)(m->_22 * 2047.0f);
            s32 m30 = (s32)(m->_30 * 2047.0f);
            s32 m31 = (s32)(m->_31 * 2047.0f);
            s32 m32 = (s32)(m->_32 * 2047.0f);

            for (j = 0; j < bone->count; j++) {
                u8 w;
                s16 vx, vy, vz;
                s32 tx, ty, tz;
                idx = bone->weights[j].idx;
                w = bone->weights[j].weight;
                vx = src[idx].x;
                vy = src[idx].y;
                vz = src[idx].z;
                tx = (vx * m00 + vy * m10 + vz * m20 + m30 * 1023) >> 11;
                ty = (vx * m01 + vy * m11 + vz * m21 + m31 * 1023) >> 11;
                tz = (vx * m02 + vy * m12 + vz * m22 + m32 * 1023) >> 11;
                out[idx].x += (tx * w) >> 8;
                out[idx].y += (ty * w) >> 8;
                out[idx].z += (tz * w) >> 8;
            }
        }
    }

    for (j = 0; j < arg1->rigidCount; j++) {
        idx = arg1->rigidIndices[j];
        out[idx].x = src[idx].x;
        out[idx].y = src[idx].y;
        out[idx].z = src[idx].z;
    }

    DCFlushRange(out, arg1->vtxCount * sizeof(struct ngc_s16vec_s));
    *arg3->vtx = out;

    if (arg1->rigidCount != 0) {
        f32 (*dstMtx)[12];
        *buf = (*buf + 3) & ~3;
        dstMtx = (f32 (*)[12])*buf;
        *buf += (arg1->maxMtxIdx + 1) * 0x30;
        for (i = 0; i < (u32)(arg1->maxMtxIdx + 1); i++) {
            dstMtx[i][0] = mtxs[i]._00;
            dstMtx[i][4] = mtxs[i]._01;
            dstMtx[i][8] = mtxs[i]._02;
            dstMtx[i][1] = mtxs[i]._10;
            dstMtx[i][5] = mtxs[i]._11;
            dstMtx[i][9] = mtxs[i]._12;
            dstMtx[i][2] = mtxs[i]._20;
            dstMtx[i][6] = mtxs[i]._21;
            dstMtx[i][10] = mtxs[i]._22;
            dstMtx[i][3] = mtxs[i]._30;
            dstMtx[i][7] = mtxs[i]._31;
            dstMtx[i][11] = mtxs[i]._32;
        }
        arg3->mtxOut = dstMtx;
    }

    i = find_skin_cache(0);
    if (i != -1) {
        lbl_8021FBA8[i] = (s32)*arg1->vtx;
        lbl_8021FBC8[i] = *arg3->vtx;
        lbl_8021FBE8[i] = 0;
        lbl_8021FC08[i] = arg3->mtxOut;
    }

    fn_800166C4(lbl_8040AD9C, 3);
}

/* Retail .rodata 0x8019216c..0x80192190 (stripped/unmatched pool). */
static const u32 unk_8019216C[9] = {
    0x44FFE000, 0x43300000, 0x80000000, 0x3B808081, 0x42415400, 0x44FFE000, 0x44FFE000, 0x3F800000,
    0x3F800000,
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

/* Retail .rodata 0x801921b4..0x80192270 (stripped/unmatched pool). */
static const u32 unk_801921B4[47] = {
    0, 0x2E2E2F6E, 0x75326170, 0x692E6C65, 0x676F6763, 0x2F6E756D, 0x6174682F, 0x6E67632F,
    0x56754D61, 0x74682E68, 0, 0x56754D74, 0x78496E69, 0x74526F74, 0x204E4F54, 0x2066756C,
    0x6C792069, 0x6D706C65, 0x6D656E74, 0x65642100, 0x2E2E2F6E, 0x75326170, 0x692E6C65, 0x676F6763,
    0x2F6E7533, 0x642F6E75, 0x646C6973, 0x745F6765, 0x6E2E6800, 0x44697370, 0x6C617920, 0x6C697374,
    0x20627566, 0x66657220, 0x6F766572, 0x666C6F77, 0x2E000000, 0x43300000, 0, 0,
    0x4B7FFFFF, 0x43300000, 0x80000000, 0x3C800000, 0x47800000, 0x3F800000, 0x42FE0000,
};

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

static const u32 unk_80192274[1] __attribute__((section(".rodata"))) = { 0 };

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

struct ngc_tex_s {
    u32 flags;
    u16 width;
    u16 height;
    u16 fmt;
    u16 mip_count;
    void *image;
    u8 pad10[0x28];
    void *palette;
};

struct ngc_mtl_full_s {
    u16 flags;
    u8 pad02[2];
    u8 tlut_obj[0xC];
    u8 tex_obj[0x20];
    u8 f30;
    u8 f31;
    u8 f32;
    u8 f33;
    u8 f34;
    u8 f35;
    u8 f36;
    u8 f37;
    s32 f38;
    s32 f3c;
    s32 f40;
    s32 f44;
    s32 f48;
    s32 f4c;
    void *f50;
    NgcColor color;
    s32 f58;
    s32 f5c;
    s32 f60;
    void *f64;
    void *f68;
    s32 f6c;
    s32 f70;
    s32 f74;
    void *f78;
    void *f7c;
    u8 pad80[0x14];
    f32 u;
    f32 v;
    u8 pad9c[0x1C];
    u8 alpha_mode;
    u8 padb9[2];
    u8 wrap_s;
    u8 wrap_t;
    u8 cull;
    u8 zmode;
    u8 lighting;
    u8 fC0;
    u8 padc1;
    u8 atst;
    u8 aref;
    u8 afail;
    u8 padc5[0xB];
    f32 r;
    f32 g;
    f32 b;
    u8 paddc[0x14];
    f32 alpha;
    s32 tid;
    u8 padf8[2];
    union {
        u16 uv;
        struct {
            u8 u;
            u8 v;
        } m;
    } uv_mode;
    f32 u_init;
    f32 v_init;
    f32 f104;
    u8 pad108[9];
    u8 fx;
};

void GXInitTexObj(void *obj, void *image_ptr, u16 width, u16 height, u32 format, s32 wrap_s, s32 wrap_t, u8 mipmap);
void GXInitTexObjCI(void *obj, void *image_ptr, u16 width, u16 height, u32 format, s32 wrap_s, s32 wrap_t, u8 mipmap, u32 tlut_name);
void GXInitTexObjLOD(void *obj, s32 min_filt, s32 mag_filt, f32 min_lod, f32 max_lod, f32 lod_bias, u8 bias_clamp, u8 do_edge_lod, s32 max_aniso);
void GXInitTlutObj(void *tlut_obj, void *lut, s32 fmt, u16 n_entries);
void (*NuErrorProlog(void *, s32))(const char *, ...);
void fn_80037028(void *, s32, s32);
void fn_8003708C(void *, s32, s32);

void fn_80032CB4(struct ngc_mtl_full_s *mtl) {
    struct ngc_tex_s *tex = NULL;
    s32 wrap_s;
    s32 wrap_t;
    s32 n_entries;
    NgcColor col;

    if (mtl->fx == 0x82 || mtl->fx == 0x84) {
        mtl->alpha_mode = 0;
    }
    if (mtl->fx == 0x81 || mtl->fx == 0x82 || mtl->fx == 0x84 || mtl->fx == 0x83) {
        mtl->lighting = 2;
        mtl->fC0 = 0;
    }
    if (mtl->lighting != 2) {
        mtl->fC0 = 0;
    }
    if (mtl->fx == 0x86 && mtl->uv_mode.uv == 0) {
        mtl->uv_mode.m.u = 2;
        mtl->u_init = 0.0f;
        mtl->f104 = 0.0f;
    }
    if (mtl->tid > 0) {
        tex = (struct ngc_tex_s *)lbl_8021FCB0[mtl->tid - 1];
        if ((u32)tex->image & 0x1F) {
            NuErrorProlog(lbl_80192290, 0x76D)("Misaligned texture image data");
        }
        if (tex->flags & 8) {
            mtl->tid = 0;
        }
    }

    memset(mtl, 0, 0x9C);
    mtl->f30 = 0;

    if (mtl->tid > 0 || mtl->tid == -100 || mtl->tid == -1 ||
        mtl->fx == 0x82 || mtl->fx == 0x97 || mtl->fx == 0x83 || mtl->fx == 0x84) {
        s32 mipmap;

        switch (mtl->wrap_s) {
        case 1:
            wrap_s = 0;
            break;
        case 0:
        case 2:
        case 3:
            wrap_s = 1;
            break;
        }

        switch (mtl->wrap_t) {
        case 1:
            wrap_t = 0;
            break;
        case 0:
        case 2:
        case 3:
            wrap_t = 1;
            break;
        }

        mipmap = 0;
        if (mtl->tid > 0) {
            mipmap = 1;
            if (tex->mip_count == 1) {
                mipmap = 0;
            }
        }

        if (mtl->tid == -100) {
            mtl->flags |= 0x4000;
        } else if (mtl->fx == 0x82 || mtl->fx == 0x97 || mtl->fx == 0x84) {
            mipmap = 0;
            mtl->flags |= 0x100;
            fn_80037028(mtl->tex_obj, 0, 0);
            if (mtl->fx == 0x97) {
                mtl->flags |= 0x2000;
            }
        } else if (mtl->tid == -1) {
            mipmap = 0;
            mtl->flags |= 8;
            fn_8003708C(mtl->tex_obj, 0, 0);
        } else if (tex->fmt == 8 || tex->fmt == 9) {
            if ((u32)tex->palette & 0x1F) {
                NuErrorProlog(lbl_80192290, 0x7CB)("Misaligned texture palette data");
            }
            mtl->flags |= 0x40;
            switch (tex->fmt) {
            case 8:
                n_entries = 16;
                break;
            case 9:
                n_entries = 256;
                break;
            }
            GXInitTlutObj(mtl->tlut_obj, tex->palette, 2, n_entries);
            GXInitTexObjCI(mtl->tex_obj, tex->image, tex->width, tex->height, tex->fmt, wrap_s, wrap_t, mipmap, 0);
        } else {
            GXInitTexObj(mtl->tex_obj, tex->image, tex->width, tex->height, tex->fmt, wrap_s, wrap_t, mipmap);
        }

        if (!(mtl->flags & 0x4000)) {
            if (mipmap) {
                GXInitTexObjLOD(mtl->tex_obj, 5, 1, 0.0f, (f32)(tex->mip_count - 1), -0.5f, 0, 0, 0);
            } else {
                GXInitTexObjLOD(mtl->tex_obj, 1, 1, 0.0f, 0.0f, 0.0f, 0, 0, 0);
            }
        }

        mtl->f30 = 0;
        if (mtl->fx == 0x81) {
            mtl->f30 = 2;
        } else if (mtl->fx == 0x83) {
            mtl->f30 = 1;
        } else if (mtl->fx == 0x82 || mtl->fx == 0x97) {
            mtl->f30 = 3;
        } else if (mtl->fx == 0x84) {
            mtl->f30 = 4;
        } else if (mtl->fx == 0x86) {
            mtl->f30 = 6;
        }

        mtl->u = 0.0f;
        mtl->v = 0.0f;
        if (mtl->uv_mode.m.u == 1 || mtl->uv_mode.m.u == 2) {
            mtl->flags |= 4;
            mtl->u = mtl->u_init;
        }
        if (mtl->uv_mode.m.v == 1 || mtl->uv_mode.m.v == 2) {
            mtl->flags |= 4;
            mtl->v = mtl->v_init;
        }
        if ((mtl->flags & 4) && mtl->f30 == 0) {
            mtl->f30 = 5;
        }
        mtl->flags |= 0x20;
    }

    if (mtl->alpha_mode != 0) {
        mtl->flags |= 0x80;
    }

    switch (mtl->alpha_mode) {
    case 1:
    case 10:
        mtl->f38 = 1;
        mtl->f3c = 4;
        mtl->f40 = 5;
        break;
    case 2:
        mtl->f38 = 1;
        mtl->f3c = 4;
        mtl->f40 = 1;
        break;
    case 3:
        mtl->f38 = 3;
        mtl->f3c = 0;
        mtl->f40 = 0;
        mtl->flags |= 0x800;
        break;
    case 6:
        mtl->f38 = 1;
        mtl->flags |= 0x400;
        mtl->f3c = 2;
        mtl->f40 = 4;
        break;
    case 4:
        mtl->f38 = 1;
        mtl->f3c = 2;
        mtl->flags |= 0x1000;
        mtl->f40 = 4;
        break;
    case 5:
        mtl->f38 = 1;
        mtl->f3c = 0;
        mtl->f40 = 5;
        break;
    case 7:
        mtl->f38 = 1;
        mtl->f3c = 4;
        mtl->f40 = 0;
        break;
    case 0:
        mtl->f38 = 0;
        mtl->f3c = 1;
        mtl->f40 = 0;
        break;
    default:
        NuErrorProlog(lbl_80192290, 0x898)("Invalid alpha mode");
        break;
    }

    switch (mtl->zmode) {
    case 0:
        mtl->f31 = 1;
        mtl->f44 = 3;
        mtl->f32 = 1;
        break;
    case 1:
        mtl->f31 = 1;
        mtl->f44 = 3;
        mtl->f32 = 0;
        break;
    case 2:
        mtl->f31 = 1;
        mtl->f44 = 7;
        mtl->f32 = 1;
        break;
    case 3:
        mtl->f31 = 0;
        mtl->f44 = 7;
        mtl->f32 = 0;
        break;
    }

    if (mtl->alpha_mode == 0 || mtl->atst == 1) {
        mtl->f48 = 7;
        mtl->f34 = 1;
    } else {
        if (mtl->aref > 0x7E) {
            mtl->f33 = 0xFF;
        } else {
            mtl->f33 = mtl->aref * 2;
            if (mtl->aref > 9) {
                mtl->f33 -= 10;
            }
        }

        switch (mtl->atst) {
        case 4:
            mtl->f48 = 2;
            break;
        case 7:
            mtl->f48 = 5;
            break;
        case 2:
            mtl->f48 = 1;
            break;
        case 3:
            mtl->f48 = 3;
            break;
        case 6:
            mtl->f48 = 4;
            break;
        case 5:
            mtl->f48 = 6;
            break;
        case 0:
            mtl->f48 = 0;
            break;
        }

        switch (mtl->afail) {
        case 0:
            mtl->f34 = 0;
            break;
        case 2:
            mtl->f34 = 1;
            break;
        case 1:
        case 3:
            if (mtl->f32 == 0) {
                mtl->f48 = 7;
                mtl->f34 = 1;
                mtl->f32 = 0;
            } else if (tex != NULL) {
                if (tex->flags & 1) {
                    mtl->f48 = 7;
                    mtl->f34 = 1;
                    mtl->f32 = 0;
                } else if (tex->flags & 2) {
                    mtl->f34 = 0;
                    mtl->f33 >>= 1;
                } else if (tex->flags & 4) {
                    mtl->f34 = 0;
                    mtl->flags |= 0x10;
                } else {
                    mtl->f34 = 0;
                    mtl->flags |= 0x10;
                }
            } else {
                mtl->f34 = 0;
                mtl->flags |= 0x10;
            }
            break;
        }
    }

    if (!(mtl->flags & 0x20)) {
        mtl->f34 = 0;
    }

    if (tex != NULL && (tex->flags & 0x10)) {
        mtl->f32 = 1;
    }

    switch (mtl->cull) {
    case 2:
        mtl->f4c = 0;
        break;
    case 0:
        mtl->f4c = 2;
        break;
    case 1:
        mtl->f4c = 1;
        break;
    case 3:
        mtl->f4c = 3;
        break;
    }

    if (mtl->fx == 0x81 || mtl->fx == 0x83) {
        mtl->f35 = 1;
        mtl->f50 = lbl_80220F44;
    } else {
        switch (mtl->lighting) {
        case 0:
        case 1:
        case 3:
            mtl->flags |= 2;
            if (mtl->fC0 == 1) {
                mtl->f35 = 1;
                mtl->f50 = lbl_80220F14;
            } else {
                mtl->f35 = 1;
                mtl->f50 = lbl_80220F20;
            }
            break;
        case 2:
            if (mtl->fC0 == 1) {
                mtl->f35 = 1;
                mtl->f50 = lbl_80220F2C;
            } else {
                mtl->f35 = 1;
                mtl->f50 = lbl_80220F38;
            }
            break;
        }
    }

    if (mtl->flags & 0x20) {
        col.r = (u8)(mtl->r * 127.0f);
        col.g = (u8)(mtl->g * 127.0f);
        col.b = (u8)(mtl->b * 127.0f);
    } else {
        col.r = (u8)(mtl->r * 255.0f);
        col.g = (u8)(mtl->g * 255.0f);
        col.b = (u8)(mtl->b * 255.0f);
    }
    if (mtl->fx == 0x81) {
        col.a = (u8)(mtl->alpha * 63.0f);
    } else {
        col.a = (u8)(mtl->alpha * 127.0f);
    }
    mtl->color = col;

    if (mtl->flags & 0x20) {
        if (mtl->lighting != 2) {
            if (mtl->fC0 == 1) {
                mtl->f36 = 1;
                mtl->f37 = 2;
                mtl->f58 = 0xFF;
                mtl->f5c = 0xFF;
                mtl->f60 = 4;
                mtl->f64 = lbl_80220E18;
                mtl->f68 = lbl_80220CB0;
                mtl->f6c = 0;
                mtl->f70 = 0;
                mtl->f74 = 0xFF;
                mtl->f78 = lbl_80220E84;
                mtl->f7c = lbl_80220D1C;
                if (mtl->flags & 0x1000) {
                    mtl->f78 = lbl_80220D64;
                }
            } else {
                mtl->f36 = 1;
                mtl->f37 = 2;
                mtl->f58 = 0xFF;
                mtl->f5c = 0xFF;
                mtl->f60 = 4;
                mtl->f64 = lbl_80220D88;
                mtl->f68 = lbl_80220CB0;
                mtl->f6c = 0;
                mtl->f70 = 0;
                mtl->f74 = 0xFF;
                mtl->f78 = lbl_80220E84;
                mtl->f7c = lbl_80220D1C;
                if (mtl->flags & 0x1000) {
                    mtl->f78 = lbl_80220D64;
                }
            }
        } else {
            mtl->f36 = 1;
            mtl->f37 = 1;
            mtl->f58 = 0;
            mtl->f5c = 0;
            mtl->f60 = 4;
            mtl->f68 = lbl_80220CD4;
            if (mtl->flags & 0x1000) {
                mtl->f64 = lbl_80220D64;
            } else if (mtl->flags & 0x400) {
                mtl->f64 = lbl_80220E60;
            } else {
                mtl->f64 = lbl_80220E3C;
            }
            if (mtl->flags & 0x80) {
                mtl->flags |= 0x200;
            }
        }
    } else {
        if (mtl->lighting != 2) {
            mtl->f37 = 1;
            mtl->f36 = 0;
            mtl->f58 = 0xFF;
            mtl->f5c = 0xFF;
            mtl->f60 = 4;
            mtl->f64 = lbl_80220D88;
            mtl->f68 = lbl_80220CF8;
            if (mtl->flags & 0x1000) {
                mtl->f64 = lbl_80220D64;
            }
        } else {
            mtl->f36 = 0;
            mtl->f37 = 1;
            mtl->f58 = 0xFF;
            mtl->f5c = 0xFF;
            mtl->f60 = 4;
            mtl->f64 = lbl_80220D88;
            mtl->f68 = lbl_80220CF8;
            if (mtl->flags & 0x1000) {
                mtl->f64 = lbl_80220D64;
            }
        }
    }

    if (mtl->f36 == 1 && (mtl->f30 == 3 || mtl->f30 == 4 || mtl->f30 == 6)) {
        mtl->f36 = 2;
    }

    if (mtl->flags & 4) {
        s32 found = 0;
        s32 free_idx = -1;
        s32 i;
        for (i = 0; i < 0x80; i++) {
            if (lbl_80220FBC[i] == 0) {
                free_idx = i;
            }
            if (lbl_80220FBC[i] == (s32)mtl) {
                found = 1;
            }
        }
        if (!found && free_idx != -1) {
            lbl_80220FBC[free_idx] = (s32)mtl;
        }
    }
}

static const u32 unk_80192380[13] = { 0x3F800000, 0, 0x3D4CCCCD, 0x3D088889, 0x3C888889, 0, 0x3DCCCCCD, 0x3F800000, 0x43300000, 0x80000000, 0, 0xBF000000, 0x437F0000 };
static const char unk_801923B4[] = "No textures left\n";

void GXBegin(s32, s32, u16);
void GXClearVtxDesc(void);
void GXLoadPosMtxImm(void *, s32);
void GXSetChanCtrl(s32, u8, s32, s32, u32, s32, s32);
void GXSetProjection(void *, s32);
void GXSetTevOp(s32, s32);
void GXSetTevOrder(s32, s32, s32, s32);
void GXSetVtxAttrFmt(s32, s32, s32, s32, s32);
void GXSetVtxDesc(s32, s32);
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
    NgcColor col;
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
