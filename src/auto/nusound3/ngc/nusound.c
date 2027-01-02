#include "types.h"

#include "lsw/nucameratypes.h"
#include "lsw/nudlisttypes.h"
#include "lsw/nufadeobj.h"
#include "lsw/nuhgobjtypes.h"
#include "lsw/nuwind.h"

extern s32 lbl_8040A494;

extern s32 lbl_8040A434;
extern void fn_800424F4(void);

extern s32 lbl_8040828C;
extern void fn_800472C0(void);

extern void fn_80035050(s32 a);

extern void fn_80045C48(s32 a, s32 b, s32 c, s32 d);

extern void fn_80046090(void);

extern void fn_800460C4(void);

struct nusound_ent_s {
    u16 h;
    u8 pad[0x3e];
};

extern s32 lbl_8040AE2C;
extern s32 lbl_8040AE34;
extern s32 lbl_8040AE38;
extern s32 lbl_8040AE30;
extern struct nusound_ent_s lbl_80348080[];

s32 fn_800484F8();
s32 fn_80047290();
s32 fn_800484C8();
s32 fn_80047260();
s32 fn_80048498();
s32 fn_800472F0(s32);
s32 fn_80048528(s32);
extern s32 lbl_80407F34;
extern s32 lbl_80407F38;
void (*NuDebugMsgProlog(s32 *, s32))(s32 *, ...);
void fn_80034FD4(s32, f32, f32);
void fn_80034FD4(s32, f32, f32);
void fn_80034FD4(s32, f32, f32);
extern volatile s32 lbl_8040A444, lbl_8040A448;
s32 CARDClose(s32 *);
s32 CARDUnmount(s32);
extern s32 lbl_80299BA0[];
extern volatile s32 lbl_8040A450;
extern volatile s32 lbl_8040A454;
extern volatile s32 lbl_8040A458;
extern volatile s32 lbl_8040A45C;
extern volatile s32 lbl_8040A460;
struct nusound_node_s {
    s32 id;
    char *name;
    struct nusound_node_s *left, *right;
};
extern s32 strcmp(const char *, const char *);
extern u32 lbl_804082D4, lbl_80408310;
void NuFadeObjUpdateArray(NUVEC **places);

extern void fn_800434C8(s32 *);
extern s32 lbl_8040A4A8;
extern s32 lbl_8040A4AC;
extern s32 lbl_8040A4B0;

void fn_80042F58(void)
{
    if (lbl_8040A434 == 0xb) { lbl_8040A434 = 0x13; fn_800424F4(); }
}

void fn_80042F8C(void)
{
    if (lbl_8040A434 == 0xb) { lbl_8040A434 = 9; lbl_8040A494 = -1; fn_800424F4(); }
}

void fn_80042FC8(void) {
    if ((s32) lbl_8040A458 != 0) {
        CARDClose(lbl_80299BA0);
        lbl_8040A45C = 0;
        lbl_8040A458 = 0;
        lbl_8040A460 = 0;
    }
    if ((s32) lbl_8040A450 != 0) {
        CARDUnmount(0);
        lbl_8040A450 = 0;
    }
    lbl_8040A460 = 0;
    lbl_8040A450 = 0;
    lbl_8040A454 = 0;
    lbl_8040A458 = 0;
    lbl_8040A45C = 0;
}

void fn_80043040(s32 pad0, s32 arg1) {
    lbl_8040A444 = 1;
    lbl_8040A448 = arg1;
}

extern void TerrainSetCur(TERRSET *terrain) asm("fn_8005A42C");
extern NuFadeObject NuFadeObjGroup[] asm("lbl_80347074");
extern int DeletePlatinst(int plat_idx) asm("fn_8005A160");
extern TERRSET *TerrainGetCur(void) asm("fn_8005A434");
extern int NuFadeObjCount asm("lbl_8040AE10");
extern int NuFadeObjDataIndex asm("lbl_8040AE20");
extern int NuFadeObjWave asm("lbl_8040AE1C");
extern int NuFadeObjDir2 asm("lbl_8040AE18");
extern int NuFadeObjDir asm("lbl_8040AE14");

void NuFadeObjInit(void) {
    TERRSET *terrain;
    int i;
    int j;
    short *platform;

    NuFadeObjDir = 0;
    NuFadeObjDir2 = 0;
    NuFadeObjWave = 0;
    NuFadeObjDataIndex = 0;
    NuFadeObjCount = 0;
    terrain = TerrainGetCur();
    for (i = 0; i < FADE_GROUPS; i++) {
        if (NuFadeObjGroup[i].used) {
            TerrainSetCur(NuFadeObjGroup[i].terrain);
            platform = NuFadeObjGroup[i].platforms;
            for (j = 0; j < NuFadeObjGroup[i].count; j++, platform++) {
                if (*platform != -1) {
                    DeletePlatinst(*platform);
                }
            }
            NuFadeObjGroup[i].used = 0;
        }
    }
    TerrainSetCur(terrain);
}

#define SQR(value) ((value) * (value))

extern void PlatInstRotate(int plat_idx, int rotates);
extern int NewPlatInst(NUMTX *mtx, int inst_id);
extern NUCAMERA global_camera asm("lbl_80313268");
extern int NuFade_Enabled asm("lbl_8040AE24");

void NuFadeObjUpdateArray(NUVEC **places) {
    int i;
    int j;
    int k;
    int near;
    TERRSET *terrain;
    NuFadeObject *group;
    NUMTX *mtx;
    short *platform;

    group = NuFadeObjGroup;
    NuFadeObjWave += 501;
    NuFadeObjDir += 133;
    NuFadeObjDir2 += 377;
    if (!NuFade_Enabled) {

        terrain = TerrainGetCur();
        for (i = 0; i < FADE_GROUPS; i++, group++) {
            if (group->used) {
                if (SQR(group->x - global_camera.mtx.m[3][0]) + SQR(group->y - global_camera.mtx.m[3][1]) + SQR(group->z - global_camera.mtx.m[3][2])
                    < group->reach2) {
                    group->near = 1;
                    if (group->collides) {
                        TerrainSetCur(group->terrain);
                        mtx = group->matrices;
                        platform = group->platforms;
                        for (j = 0; j < group->count; j++, mtx++, platform++) {

                            near = 0;
                            for (k = 0; k < SCENERY_PLACES; k++) {
                                if (places[k]) {
                                    if (SQR(mtx->_30 - places[k]->x) + SQR(mtx->_31 - places[k]->y) + SQR(mtx->_32 - places[k]->z) < 4.0f) {
                                        near = 1;
                                        break;
                                    }
                                }
                            }
                            if (near) {
                                if (*platform == -1) {
                                    *platform = NewPlatInst(mtx, group->instance);
                                    PlatInstRotate(*platform, 1);
                                }
                            } else if (*platform != -1) {
                                DeletePlatinst(*platform);
                                *platform = -1;
                            }
                        }
                    }
                } else {
                    group->near = 0;
                }
            }
        }
        TerrainSetCur(terrain);
    }
}

/* Retail .rodata 0x80193D6C..0x80193D78 (stripped/unmatched pool). */
static const u32 unk_80193D6C[3] = { 0, 0x2D2FEBFF, 0 };

static const char unk_80193D78[] = "../nu2api.legogc/numath/ngc/VuMath.h";

static const char unk_80193DA0[] = "VuMtxInitRot NOT fully implemented!";

static const u32 unk_80193DC4[28] = { 0x4B189680, 0xCB189680, 0x49F42400, 0x3F000000, 0x3F800000, 0x46000000, 0x3F400000, 0x3E19999A, 0, 0x43300000, 0x80000000, 0x3F000000, 0x3F800000, 0x3E4CCCCD, 0x3EB33333, 0x3D4CCCCD, 0x3E428F5C, 0x49742400, 0x3EE66666, 0x3916FEB5, 0x3C449BA6, 0x3E99999A, 0x3E800000, 0x3A23D70B, 0x3CCCCCCD, 0x3F800000, 0, 0x2D2FEBFF };

/* Extra TU header copies, stripped pool, and nusound.c __FILE__ (0x80193E34..0x80193F60). */
static const u32 unk_80193E34[1] __attribute__((section(".rodata"))) = { 0 };

static const char unk_80193E38[] = "../nu2api.legogc/numath/ngc/VuMath.h";

static const char unk_80193E60[] = "VuMtxInitRot NOT fully implemented!";

static const char unk_80193E84[] = "DAVE_RAIN";

static const u32 unk_80193E90[20] = { 0x47F12000, 0, 0x3E800000, 0x42800000, 0x42D55555, 0x3F800000, 0x40400000, 0, 0x43300000, 0x80000000, 0x3E000000, 0x45800000, 0x38000000, 0x41000000, 0x3F400000, 0x47FFFF00, 0xC1700000, 0x42700000, 0, 0x3F800000 };

static const char unk_80193EE0[] = "../nu2api.legogc/numath/ngc/VuMath.h";

static const char unk_80193F08[] = "VuMtxInitRot NOT fully implemented!";

void fn_80043484(s32 value)
{
    s32 args[8];
    s32 i;
    for (i = 1; i < 8; i++)
        args[i] = 0;
    args[0] = value;
    NuFadeObjUpdateArray(args);
}

void fn_80043F1C(void)
{
    s32 i;
    lbl_8040AE34 = 0;
    lbl_8040AE38 = 0;
    lbl_8040AE30 = 0;
    lbl_8040AE2C = 0;
    for (i = 255; i >= 0; i--) {
        lbl_80348080[i].h = 0;
    }
}

void fn_80043F58(s32 value)
{
    s32 args[8];
    s32 i;
    for (i = 1; i < 8; i++)
        args[i] = 0;
    args[0] = value;
    fn_800434C8(args);
}
void fn_80043F9C(void)
{
}

s32 (*NuWarningProlog(s32 *, s32))();
static const char lbl_80193F2C[] = "../nu2api.legogc/nusound3/ngc/ngc_obj/../nusound.c";

/* Pool of asm-only NuSoundInitV (retail .rodata 0x80193F60..0x80193F9C). */
static const char unk_80193F60[] = "NuSoundInitV called";

static const char unk_80193F74[] = "NuSoundInitV: Multiple initialisations\n";

void NuSoundSetRequestTable(s32 arg0, s32 arg1) {
    s32 count;

    count = arg1;
    NuWarningProlog((s32 *)lbl_80193F2C, 0x9A)((s32 *)"NuSoundSetRequestTable called");
    if ((s32) (count * 0x10) > (s32) lbl_8040A4A8) {
        NuDebugMsgProlog((s32 *)lbl_80193F2C, 0x9E)((s32 *)"************************************WARNING***************************************");
        NuDebugMsgProlog((s32 *)lbl_80193F2C, 0x9F)((s32 *)"************************************WARNING***************************************");
        NuDebugMsgProlog((s32 *)lbl_80193F2C, 0xA0)((s32 *)"************************************WARNING***************************************");
        NuDebugMsgProlog((s32 *)lbl_80193F2C, 0xA1)((s32 *)"NuSoundSetRequestTable - tablesize x 16 exceeds max samples passed to NuSoundInitV");
        NuDebugMsgProlog((s32 *)lbl_80193F2C, 0xA2)((s32 *)"truncating from %d to %d", count, lbl_8040A4A8 / 16);
        NuDebugMsgProlog((s32 *)lbl_80193F2C, 0xA3)((s32 *)"************************************WARNING***************************************");
        NuDebugMsgProlog((s32 *)lbl_80193F2C, 0xA4)((s32 *)"************************************WARNING***************************************");
        NuDebugMsgProlog((s32 *)lbl_80193F2C, 0xA5)((s32 *)"************************************WARNING***************************************");
        count = lbl_8040A4A8 / 16;
    }
    lbl_8040A4AC = arg0;
    lbl_8040A4B0 = count;
}

s32 fn_80044AE0(void)
{
    return 0;
}

s32 fn_80044AE8(void)
{
    return 0;
}

s32 fn_80044AF0(s32 a)
{
    if (a == lbl_8040828C) { fn_800472C0(); }
    return 0;
}

void fn_80044B20(void)
{
}

void fn_80044B24(s32 a, s32 b)
{
    fn_80045C48(a, 0, b, 0);
}

void fn_80044B50(s32 a, s32 b)
{
    fn_80045C48(a, 0, b, 0);
}

void fn_80044B7C(s32 arg0) {
    if (arg0 == 0) {
        fn_800472C0();
    }
    if (arg0 == 1) {
        fn_800484F8();
    }
}

void fn_80044BB8(s32 arg0) {
    if (arg0 == 0) {
        fn_80047290();
    }
    if (arg0 == 1) {
        fn_800484C8();
    }
}

void fn_80044BF4(s32 arg0) {
    if (arg0 == 0) {
        fn_80047260();
    }
    if (arg0 == 1) {
        fn_80048498();
    }
}

void fn_80044C30(s32 arg0, s32 arg1) {
    if (arg0 == 0) {
        fn_800472F0(arg1);
    }
    if (arg0 == 1) {
        fn_80048528(arg1);
    }
}

extern s32 (*NuErrorProlog(s32 *, s32))(s32 *, ...);
/* Pool of asm-only NuRndrWaterRip, fn_800450C0, fn_80044668 (retail .rodata 0x80194080..0x801940C4). */
static const char unk_80194080[] = "Aborting load\n";

static const char unk_80194090[] = "Too many SFX for sort\n";

static const u32 unk_801940A8[3] = { 0x43300000, 0, 0x40400000 };

static const char unk_801940B4[] = "unhandled case";

s32 fn_80044C78(s32 id) {
    u32 *p = &lbl_80408310;
    u32 state;
    if (id == 0)
        p = &lbl_804082D4;
    state = *p;
    switch (state) {
    case 0:
    case 4:
        return 0;
    case 1:
    case 2:
        return 2;
    case 3:
        return 1;
    default:
        return NuErrorProlog((s32 *)lbl_80193F2C, 0x3b8)((s32 *)"Unknown music state.");
    }
}

void fn_80044D0C(void)
{
}

s32 fn_80044D10(void)
{
    return 0;
}

s32 fn_80044D18(void)
{
    return 0;
}

void fn_80044D20(void) {
    fn_80046090();
    fn_800472C0();
    fn_800460C4();
}

void fn_80044D48(void)
{
}

void fn_80044D4C(void)
{
    fn_800460C4();
}

s32 fn_80044D6C(void)
{
    return 0;
}

s32 fn_80044D74(void)
{
    return 0;
}

s32 fn_80044D7C(void)
{
    return 0;
}

s32 fn_80044D84(void)
{
    return 0;
}

void fn_80044D8C(void)
{
}

static const char lbl_801940DC[] = "\n**NuSoundSetReverb";

void fn_80044D90(s32 arg0, s32 arg1, s32 arg2, f32 fpad0, f32 farg1, f32 farg2) {
    fn_80045C48(arg1, 1, arg2, arg0);
    if ((farg1 > 0.0f) || (farg2 > 0.0f)) {
        fn_80034FD4(0, farg1, farg2);
        fn_80034FD4(1, farg1, farg2);
    }
}

void fn_80044E0C(s32 arg0, s32 arg1, s32 arg2, f32 fpad0, f32 farg1, f32 farg2) {
    fn_80045C48(arg1, 0, arg2, arg0);
    if ((farg1 > 0.0f) || (farg2 > 0.0f)) {
        fn_80034FD4(0, farg1, farg2);
        fn_80034FD4(1, farg1, farg2);
    }
}

void fn_80044E88(s32 arg0, s32 arg1, s32 arg2, f32 fpad0, f32 farg1, f32 farg2) {
    fn_80045C48(arg1, 0, arg2, arg0);
    if ((farg1 > 0.0f) || (farg2 > 0.0f)) {
        fn_80034FD4(0, farg1, farg2);
        fn_80034FD4(1, farg1, farg2);
    }
}

void fn_80044F04(void)
{
    fn_80046090();
}

void fn_80044F24(void)
{
}

void fn_80044F28(s32 *arg0, f32 fpad0, f32 farg1, f32 farg2) {
    if ((farg1 > 0.0f) || (farg2 > 0.0f)) {
        fn_80034FD4(*arg0, farg1, farg2);
    }
}

/* Stripped pool (retail .rodata 0x80194100..0x8019410C); fn_800450C0 emits 0x80194110..0x8019411C. */
static const u32 unk_80194100[3] = { 0x43300000, 0, 0x467FFC00 };

/* Retail .rodata 0x8019410C..0x80194110 (stripped/unmatched pool). */
static const u32 unk_8019410C[1] __attribute__((section(".rodata"))) = { 0 };

void fn_80044F6C(s32 arg0, s32 arg1) {
    if (arg0 == 0) {
        fn_80035050(0);
        lbl_80407F34 = arg0;
    } else {
        lbl_80407F34 = 1;
    }
    if (arg1 == 0) {
        fn_80035050(1);
        lbl_80407F38 = arg1;
        return;
    }
    lbl_80407F38 = 1;
}

void fn_80044FD4(void)
{
    fn_80035050(0);
    fn_80035050(1);
}

void fn_80045000(void)
{
}

s32 fn_80045004(void) {
    NuDebugMsgProlog((s32 *)lbl_80193F2C, 0x3F7)((s32 *)lbl_801940DC);
    return 1;
}

void fn_8004504C(void)
{
}

void fn_80045050(struct nusound_node_s *root, struct nusound_node_s *node) {
    struct nusound_node_s *child;

    if (strcmp(node->name, root->name) > 0) {
        child = root->right;
        if (child == NULL) {
            root->right = node;
            return;
        }
        goto block_4;
    }
    child = root->left;
    if (child != NULL) {
block_4:
        fn_80045050(child, node);
        return;
    }
    root->left = node;
}

extern u32 OSGetTick(void);
extern void fn_80038058();
extern s32 fn_800385BC(void);
extern void fn_800457D4();
extern u32 lbl_8040A4B4;
extern s32 lbl_8040A4B8;

struct nusnd_tree_s {
    s16 id;
    u8 pad2[2];
    s32 val;
    struct nusnd_tree_s *left;
    struct nusnd_tree_s *right;
};

void fn_800450C0(struct nusnd_tree_s *node)
{
    if (fn_800385BC() != 0) {
        NuDebugMsgProlog((s32 *)lbl_80193F2C, 0xE2)((s32 *)unk_80194080);
        return;
    }
    if (node->left != NULL) {
        fn_800450C0(node->left);
    }
    fn_800457D4(node->val, node->id);
    if (lbl_8040A4B8 == 0 && (f32)((u32)(OSGetTick() - lbl_8040A4B4) / (((struct { u8 pad[0xF8]; u32 busClock; } *)0x80000000)->busClock >> 2)) > 3.0f) {
        fn_80038058();
        lbl_8040A4B8 = 1;
    }
    if (node->right != NULL) {
        fn_800450C0(node->right);
    }
}

static const u32 unk_8019411C[1] __attribute__((section(".rodata"))) = { 0 };
