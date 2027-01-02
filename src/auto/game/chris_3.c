#include "types.h"
#include "game/levels.h"
#include "game/turret.h"
#include "numath/nuvec.h"
#include "numath/nuvec_ps.h"

#include "lsw/aiscript.h"
#include "lsw/gametypes.h"
#include "lsw/nutrig.h"
#include "lsw/world.h"
#include "lsw/game.h"
#include "lsw/gameids.h"
#include "lsw/nudlisttypes.h"
#include "lsw/nutexanm.h"

/* Retail .rodata 0x801AF088..0x801AF0D4 (stripped/unmatched pool). */
static const u32 unk_801AF088[19] = {
    0x2E2E2F6E, 0x75326170, 0x692E6C65, 0x676F6763, 0x2F6E756D, 0x6174682F, 0x6E67632F, 0x56754D61,
    0x74682E68, 0, 0x56754D74, 0x78496E69, 0x74526F74, 0x204E4F54, 0x2066756C, 0x6C792069,
    0x6D706C65, 0x6D656E74, 0x65642100,
};

struct fn_80140918_s {
    s32 x;
    s32 y;
    s32 z;
};
extern struct fn_80140918_s lbl_801E1774[];

s32 SetHint(s32, s32);
s32 CurrentHintId();
extern f32 lbl_80408E9C;
extern f32 lbl_80409578;
extern s32 lbl_80409AC0;
extern f32 lbl_8040A794;

s32 fn_80140E78(void *);

struct CHRISBUFFER_s {
    void *entries;
    s32 capacity;
    s32 count;
};

struct CHRISLEVELDATA_s {
    u8 pad00000[0x636D0];
    struct CHRISBUFFER_s buffer;
    u8 pad636DC[0x44];
    f32 upperBound;
    f32 lowerBound;
    f32 field63728;
    f32 target;
    f32 current;
    s32 field63734;
};

struct CHRISACTION_s {
    s32 kind;
    f32 value;
};

struct CHRIS43468_s {
    f32 field00[4];
    struct CHRISACTION_s *actions;
    struct CHRISACTION_s *action;
    s32 nextAction;
    s32 actionKind;
    u8 pad20[4];
    f32 remaining;
    u8 pad28[4];
    struct CHRISLEVELDATA_s *data;
};

extern struct CHRISACTION_s lbl_801E17C0[];
extern f32 lbl_802E9B40[4];

void *memset(void *dest, int ch, unsigned int count);

struct MINIKITMESSAGE_s {
    u8 pad00[0x7E];
    s16 field7E;
    s16 field80;
};

f32 NuFmod(f32 dividend, f32 divisor);
extern f32 lbl_803E8394[];

struct CHRISLEVELENTRY_s {
    u8 pad00[0x6C];
    f32 field6C;
};

struct CHRISVALUE_s {
    f32 threshold;
    f32 value;
};

extern f32 lbl_80409B70;

struct CHRISSPLINE_s;

struct CHRISFIGHTER_s {
    struct numtx_s transform;
    u8 pad040[0x20];
    struct nuvec4_s field60;
    u8 pad070[0x10];
    struct nuvec_s field80;
    f32 field8C;
    u8 pad090[0x30];
    s32 pitch;
    s32 yaw;
    u8 pad0C8[8];
    s32 fieldD0;
    struct CHRISSPLINE_s *spline;
    f32 fieldD8;
    f32 fieldDC;
    f32 fieldE0;
    u8 pad0E4[0xC];
    f32 fieldF0;
    f32 fieldF4;
    u8 pad0F8[4];
    s16 fieldFC;
    s16 fieldFE;
    s16 field100;
    u8 pad102[6];
    s32 field108;
    s32 field10C;
    s32 enabled;
    u8 pad114[4];
    s32 field118;
    s32 field11C;
    s32 field120;
    s32 field124;
    u8 pad128[8];
};

struct CHRISWING_s {
    u8 pad000[0x30];
    struct nuvec_s position;
    u8 pad03C[4];
    struct CHRISFIGHTER_s fighters[5];
    struct nuvec_s velocity;
    f32 field63C;
    struct nuvec_s localPosition;
    u8 pad64C[4];
    struct nuvec_s nextPosition;
    u8 pad65C[0xC];
    s32 enabled;
    s32 mode;
    u8 pad670[4];
    s32 field674;
    f32 remainingTime;
    f32 speed;
};

s32 ProcessStarFighter(struct CHRISFIGHTER_s *fighter, struct CHRISBUFFER_s *buffer);
extern struct numtx_s lbl_803E0158;
extern struct nuvec_s lbl_803E0188;

void fn_8002A3A8(struct nugscn_s *scene);

struct CHRISSAVEPROGRESS_s {
    u8 pad0[0x10];
    s16 unk10[0x7F];
    u8 pad10E[2];
    struct {
        u8 pad0[2];
        u8 superkit;
        u8 unk3;
        u8 unk4;
        u8 pad5[3];
    } levels[22];
};

extern struct CHRISSAVEPROGRESS_s lbl_803E0298;
extern u8 gSuperkitTotal[];
extern u8 lbl_8040B0FF;

s32 NuStrCmp(char *a, char *b);
extern char lbl_801E1780[2][16];

struct CHRISPROGRESSCONFIG_s {
    u8 pad0[0x10];
    char *directory;
    char *file;
    u8 pad18[0x33 - 0x18];
    u8 unk33;
    u8 pad34[0x68 - 0x34];
};

extern struct CHRISPROGRESSCONFIG_s lbl_801DC074[];

s32 NuStrICmp(char *, char *);

s32 NuSpecialGetInstanceix(struct nuhspecial_s *);
s32 fn_8005A5F8(s32);

s32 NuSpecialFind(struct nugscn_s *, struct nuhspecial_s *, char *, s32);

struct CHRISVEC4_s {
    struct nuvec_s xyz;
    f32 w;
};

u16 qrand(void);
void MakeWingFormation(struct nuvec_s *start, struct nuvec_s *end, s32 mode, f32 value);

s32 fn_8000ABDC(f32 a, f32 b);
void fn_8000E318(struct numtx_s *matrix, s32 angle);
void fn_8000E498(struct numtx_s *matrix, s32 angle);
void fn_8000E608(struct numtx_s *matrix, s32 angle);

extern char str_SourceFile_Chris[];
extern char str_Assert_ChrisSLevel_OutOfMem[];
extern void (*NuErrorProlog(char *, s32))(char *, ...);

s32 NuStrCpy(char *dest, char *source);
void NuStrCat(char *dest, char *source);
s32 fn_8002A4B0(u32 *buf, u32 *bufend, char *name);
struct CHRISMINIKITOBJECT_s {
    struct nuhspecial_s special;
    struct numtx_s transform;
    u8 pad4C[0x64 - 0x4C];
    u8 variant;
    u8 pad65[2];
    u8 variantIndex; /* InitMiniKit numbers objects of each variant */
};
struct CHRISMINIRUNNERNAMES_s {
    char *names[6];
};
extern s32 lbl_8040B0FC;
struct numtx_s *NuSpecialGetDrawMtx(struct nuhspecial_s *);
s32 sprintf(char *, const char *, ...);
extern s32 lbl_804017F8[6];
extern char lbl_801E17A0[6][5];
struct ChrisBolt {
    struct numtx_s transform;
    struct CHRISVEC4_s velocity;
    f32 duration;
    u8 pad54[4];
    s32 owner;
    u8 pad5C[4];
};
struct ChrisBoltPool {
    struct ChrisBolt *bolts;
    s32 count;
    s32 next;
};
extern struct numtx_s lbl_80313268;
extern char lbl_801AF364[];
extern char lbl_801AF378[];
extern char lbl_801AF390[];
extern f32 lbl_801AF3A4[];
extern f32 lbl_801AF3A8[];
void fn_8006DCD4(const char *name, void *pos);

static inline struct ChrisBolt *ChrisBolt_Allocate(struct ChrisBoltPool *pool)
{
    struct ChrisBolt *start, *end, *bolt, *base;

    start = pool->bolts + pool->next;
    end = pool->bolts + pool->count;
    for (bolt = start; bolt < end; ++bolt) {
        if (bolt->duration == lbl_801AF3A4[0])
            goto found;
    }
    base = pool->bolts;
    for (bolt = base; bolt < start; ++bolt) {
        if (bolt->duration == lbl_801AF3A4[0])
            goto found;
    }
    return NULL;
found:
    pool->next = bolt - pool->bolts;
    memset(bolt, 0, sizeof(*bolt));
    return bolt;
}
struct ChrisStripMaterial {
    u8 pad0[0xCC];
    s32 fieldCC;
};
struct ChrisPoolNode {
    struct numtx_s transform;
    struct nuvec_s velocity;
    struct ChrisStripMaterial *material;
    f32 radius;
    f32 firstRadius;
    f32 lastRadius;
    u32 colour;
    u32 firstColour;
    u32 lastColour;
    f32 age;
    f32 duration;
    f32 delay;
    u16 flags;
    u8 pad76[2];
    struct ChrisPoolNode *next;
    struct ChrisPoolNode *previous;
};
struct ChrisPool {
    u16 capacity;
    u16 count;
    struct ChrisPoolNode *nodes;
    struct ChrisPoolNode *free;
    struct ChrisPoolNode *head;
    struct ChrisPoolNode *tail;
};
extern struct ChrisPoolNode **lbl_80409A60;
struct ChrisCameraPlayer {
    u8 pad000[0x6C];
    struct nuvec_s position;
    u8 pad078[0x194];
    u32 flags;
};
extern struct ChrisCameraPlayer *gPlayer1Pointer[];
extern char MenuHeader[];
extern f32 lbl_801AF5DC[];
extern f32 lbl_801AF5E0[];
extern f32 lbl_801AF5E4[];
extern f32 lbl_801AF5E8[];
extern f32 lbl_801AF5EC[];
extern f32 lbl_801AF5F0[];
extern f32 lbl_801AF5F4[];
extern f32 lbl_801AF5F8[];
extern f32 lbl_80409B5C;
extern f32 lbl_80409B60;
extern f32 lbl_80409B64;
extern f32 lbl_80409B68;
extern f32 lbl_80409B6C;
void fn_8000DDD0(struct numtx_s *transform, s32 angle);
void fn_8000E540(struct numtx_s *transform, s32 angle);
void NuVec4MtxTransformVU0(struct nuvec4_s *dest, struct nuvec4_s *src, struct numtx_s *transform);
void *NewRayCast(struct nuvec_s *position, struct nuvec_s *delta, f32 radius, void *context);
void NewGameCameraShake(void *camera, f32 amplitude, f32 duration, f32 speed);
void JudderGameCamera(void *camera, s32 mode, s32 flags, f32 duration);
f32 fn_8000C038(void);
struct ChrisSplinePoint {
    struct nuvec_s position;
    f32 value;
};
struct CHRISSPLINE_s {
    struct ChrisSplinePoint points[64];
    s32 count;
    u8 pad404[0x10];
    f32 lengths[64];
    u8 pad514[0xA];
    u16 field51E;
    s32 field520;
    s32 type;
};
extern f32 lbl_801AF3B8[];
extern f32 lbl_801AF3BC[];
extern f32 lbl_801AF3C0[];
extern f32 lbl_801AF3C4[];
extern f32 lbl_801AF3C8[];
extern struct nuvec_s lbl_801D5964;
extern const f32 lbl_801AF080[];
extern s32 lbl_80409A68;
f32 fn_8000CB50(struct nuvec4_s *v);
extern struct nuvec_s lbl_801D597C;
struct nuvtx_tc1_s {
    struct nuvec_s pnt, nrm;
    s32 diffuse;
    f32 tc[2];
};
extern s32 NuRndrTriStrip3dClip(struct nuvtx_tc1_s *, s32, struct numtx_s *, s32);
struct chris_quad_s {
    struct numtx_s mtx;
    u8 pad40[0xC];
    s32 mtl;
    f32 radius;
    u8 pad54[8];
    u8 r, g, b, a;
};

void *memset();

/* Stand-in for a stripped deferred function: retail emits LoadMiniKit's path strings
 * "levels\\", "\\" and ".gsc" here, before InitMiniKit's, and LoadMiniKit reuses them. */
inline void chris_stripped_801AF0D4(char *path, char *dir, char *file)
{
    NuStrCpy(path, "levels\\");
    NuStrCat(path, dir);
    NuStrCat(path, "\\");
    NuStrCat(path, file);
    NuStrCat(path, ".gsc");
}

void InitMiniKit(struct CHRISMINIKIT_s *kit, u32 *cursor, u32 *limit)
{
    char name[0x40];

    if (kit->scene != NULL) {
        s32 index;

        memset(lbl_804017F8, 0, sizeof(lbl_804017F8));
        *cursor = (*cursor + 3) & ~3;
        kit->objects = (struct CHRISMINIKITOBJECT_s *)*cursor;
        for (index = 0; index < 100; index++) {
            u8 previous = kit->count;
            s32 variant;

            for (variant = 0; variant < 6; variant++) {
                sprintf(name, "%s_%s_%.2i", lbl_801DC074[kit->level].file,
                        lbl_801E17A0[variant], index);
                if (NuSpecialFind(kit->scene, &kit->objects[kit->count].special, name, 1)) {
                    struct numtx_s *transform = NuSpecialGetDrawMtx(&kit->objects[kit->count].special);
                    kit->objects[kit->count].transform = *transform;
                    kit->objects[kit->count].variant = variant;
                    kit->objects[kit->count].variantIndex = lbl_804017F8[variant]++;
                    kit->count++;
                }
            }
            if (previous == kit->count) {
                sprintf(name, "%s_%.2i", lbl_801DC074[kit->level].file, index);
                if (NuSpecialFind(kit->scene, &kit->objects[kit->count].special, name, 1)) {
                    struct numtx_s *transform = NuSpecialGetDrawMtx(&kit->objects[kit->count].special);
                    kit->objects[kit->count].transform = *transform;
                    kit->objects[kit->count].variant = 3;
                    kit->count++;
                }
            }
        }
        if (kit->count != 0) {
            *cursor += kit->count * sizeof(*kit->objects);
        } else {
            kit->objects = NULL;
        }
    } else {
        kit->level = -1;
    }
}

/* Retail .rodata 0x801AF0FC..0x801AF134 (stripped/unmatched pool). */
static const u32 unk_801AF0FC[14] = {
    0, 0xBDCCCCCD, 0x3F800000, 0x3FC00000, 0xBF800000, 0x47000000, 0x3D4CCCCD, 0xBDCCCCCD,
    0, 0x46800000, 0x3F800000, 0x47800000, 0x43B60000, 0x40000000,
};

s32 AddGameDebris(void *, s32, void *);
void *AddGameMessage(void *, void *, void *, s32, s32, s32, s32, f32, f32, f32);
void GameMsgUpdate_MiniKit(struct MINIKITMESSAGE_s *msg);
extern s32 gMinikitTotal;
extern s32 lbl_80408FE0;
extern s32 lbl_804093C8;
extern s32 lbl_8040948C;
extern f32 lbl_80409978;
extern f32 lbl_80409ABC;
extern s32 lbl_80409AC0;
extern f32 lbl_80409AC4;
extern f32 lbl_80409ACC;
extern f32 lbl_80409AD0;
extern f32 lbl_8040A794;
extern s32 lbl_8040AFB8;
extern void (*lbl_8040B1C8)(struct MINIKITMESSAGE_s *);
extern f32 lbl_8040B1E0;

void PickupMiniPiece(void *arg0)
{
    if (*(s32 *)((u8 *)lbl_80409410 + 0x1614) != 0) {
        struct nuvec_s v1 = { 0.0f, lbl_80409AC4 + lbl_80409AD0, 1.0f };
        lbl_8040948C = 0xEA;
        lbl_8040B1C8 = GameMsgUpdate_MiniKit;
        AddGameMessage(0, arg0, &v1, 0, 0, 0, 0x12D, lbl_8040AFB8 != 0 ? lbl_80409978 : 1.0f, lbl_80409ACC, lbl_80409ABC);
        lbl_8040B1E0 = lbl_80409ABC + 1.0f;
        if (lbl_803E0298.levels[lbl_804093C8].unk4 < lbl_801DC074[lbl_804093C8].unk33) {
            lbl_803E0298.levels[lbl_804093C8].unk4++;
            gMinikitTotal++;
            if (lbl_80408FE0 != 0) {
                if (lbl_803E0298.levels[lbl_804093C8].unk4 == 1) {
                    lbl_8040A794 = 1.0f;
                    lbl_80409AC0 = 0x25F;
                } else if (lbl_803E0298.levels[lbl_804093C8].unk4 == 10) {
                    lbl_8040A794 = 1.0f;
                    lbl_80409AC0 = 0x260;
                }
            }
        }
        AddGameDebris(*(void **)((u8 *)lbl_80409410 + 0x1B8), 0x11, arg0);
        fn_8006DCD4("MK-Pickup", arg0);
    }
}

#define SIN16_(angle) NuSinApprox_((int)(angle))

extern float PANEL_MINIKITCOUNTY asm("lbl_80409AD8");
extern void Text3D(unsigned char *text, float x, float y, float z, float scale_x, float scale_y, float scale_z,
    int align, unsigned char red, unsigned char green, unsigned char blue);
extern float PANEL_MINIKITCOUNTSCALE asm("lbl_80409AD4");
extern worldinfo_s *WORLD asm("lbl_80409410");
extern float PANEL_MINIKITY asm("lbl_80409AD0");
extern int DrawPanel3DObjectNoAlpha(float x, float y, float z, float scale_x, float scale_y, float scale_z,
    unsigned short rot_x, unsigned short rot_y, unsigned short rot_z, NUHSPECIAL *special, int order);
extern float PANEL_MINIKITSCALE asm("lbl_80409ACC");
extern float NuSinApprox_(int angle) asm("NuSinApprox");
extern TIMER_s GlobalTimer asm("lbl_803E8394");
extern float NuFmod_(float x, float y) asm("NuFmod");
extern float KITPOS2Y asm("lbl_80409AC8");
extern float KITPOSY asm("lbl_80409AC4");

void DrawMiniKitCount(float slide, float scale, int number, int total) {
    char text[32];
    unsigned short yrot;
    unsigned short xrot;
    float height;
    float size;

    height = KITPOS2Y + (KITPOSY - KITPOS2Y) * SIN16_(slide * NU_QUARTER_TURN);
    if (WORLD->objects[OBJ_MINI_KIT_PICKUP].obj.display) {
        yrot = (int)((NuFmod_(GlobalTimer.time, 4.0f) / 4.0f) * NU_TURN);
        xrot = (int)(SIN16_(yrot * 2) * 1820.0f);
        size = PANEL_MINIKITSCALE * scale;
        DrawPanel3DObjectNoAlpha(0.0f, height + PANEL_MINIKITY, 1.0f, size, size, size, xrot, yrot, 0,
            &WORLD->objects[OBJ_MINI_KIT_PICKUP].obj, 2);
    }
    sprintf(text, "%i/%i", number, total);
    size = PANEL_MINIKITCOUNTSCALE * scale;
    Text3D(text, 0.0f, height + PANEL_MINIKITCOUNTY, 1.0f, size, size, size, 0, 255, 0, 127);
}

void LoadSuperKit(struct CHRISMINIRUNNER_s *runner, u32 *cursor, u32 *end)
{
    char name[0x40];
    struct CHRISMINIRUNNERNAMES_s directions = {{"NegX", "PosX", "NegY", "PosY", "NegZ", "PosZ"}};
    u32 limit;
    s32 i;

    runner->scene = NULL;
    runner->objects = NULL;
    *cursor = (*cursor + 0x3F) & ~0x3F;
    limit = *end;
    runner->scene = (struct nugscn_s *)fn_8002A4B0(cursor, &limit, "levels\\bonus\\mini_runner\\mini_runner.gsc");
    if (runner->scene != NULL) {
        s32 total = lbl_8040B0FC;
        i = 0;
        *cursor = (*cursor + 3) & ~3;
        runner->objects = (struct CHRISMINIKITOBJECT_s *)*cursor;
        if (i < total) {
            do {
                s32 variant;
                s32 number;
                char **direction;

                variant = 0;
                number = i + 1;
                direction = directions.names;

                do {
                    sprintf(name, "mini_runner_%s_%.2i", *direction, number);
                    direction++;
                    if (NuSpecialFind(runner->scene, &runner->objects[i].special, name, 1)) {
                        struct numtx_s *transform = NuSpecialGetDrawMtx(&runner->objects[i].special);
                        runner->objects[i].transform = *transform;
                        runner->objects[i].variant = variant;
                        break;
                    }
                    variant++;
                } while (variant < 6);
                i = number;
            } while (i < lbl_8040B0FC);
        }
        *cursor += lbl_8040B0FC * sizeof(*runner->objects);
    }
}

void LoadMiniKit(struct CHRISMINIKIT_s *kit, s32 level, u32 *cursor, u32 *limit)
{
    char path[0x100];
    u32 limitCopy;

    kit->scene = NULL;
    kit->objects = NULL;
    kit->count = 0;
    kit->level = -1;
    if (level != -1 && lbl_801DC074[level].file != NULL) {
        NuStrCpy(path, "levels\\");
        NuStrCat(path, lbl_801DC074[level].directory);
        NuStrCat(path, "\\");
        NuStrCat(path, lbl_801DC074[level].file);
        NuStrCat(path, "\\");
        NuStrCat(path, lbl_801DC074[level].file);
        NuStrCat(path, ".gsc");
        *cursor = (*cursor + 0x3f) & ~0x3f;
        limitCopy = *limit;
        kit->scene = (struct nugscn_s *)fn_8002A4B0(cursor, &limitCopy, path);
        if (kit->scene != NULL) {
            kit->level = level;
        }
    }
}

void CollectAllMiniKits(void)
{
    s32 i;
    struct CHRISPROGRESSCONFIG_s *config = lbl_801DC074;

    for (i = 0; i < 22; i++) {
        lbl_803E0298.levels[i].unk4 = config->unk33;
        lbl_803E0298.levels[i].unk3 = 1;
        config++;
    }
    for (i = 0x7E; i >= 0; i--) {
        lbl_803E0298.unk10[i] = -1;
    }
}

void CollectAllSuperKitPieces(void)
{
    s32 i;

    for (i = 21; i >= 0; i--) {
        lbl_803E0298.levels[i].superkit = 1;
    }
    gSuperkitTotal[0] = lbl_8040B0FF;
}

void DestroyMiniKit(struct lbl_80409410_s *level)
{
    struct nugscn_s *scene = level->miniKit.scene;

    if (scene != NULL) {
        fn_8002A3A8(scene);
        level->miniKit.scene = NULL;
        level->miniKit.objects = NULL;
        level->miniKit.count = 0;
    }
}

void DestroySuperKit(struct lbl_80409410_s *level)
{
    struct nugscn_s *scene = level->miniRunner.scene;

    if (scene != NULL) {
        fn_8002A3A8(scene);
        level->miniRunner.scene = NULL;
        level->miniRunner.objects = NULL;
    }
}

void GameMsgUpdate_MiniKit(struct MINIKITMESSAGE_s *message)
{
    s32 phase;

    phase = (s32)(NuFmod(lbl_803E8394[0], 4.0f) * 0.25f * 65536.0f);
    message->field80 = phase;
    message->field7E = (s16)(NuSinApprox((phase & 0xFFFF) * 2) * 1820.0f);
}

void UpdateMiniHint(void) {
    if ((s32) lbl_80409AC0 != -1) {
        if (lbl_8040A794 > 0.0f) {
            lbl_8040A794 -= lbl_80408E9C;
            return;
        }
        if ((lbl_80409578 == 1.0f) && (CurrentHintId() == -1)) {
            SetHint(lbl_80409AC0, 0);
        }
    }
}

/* Retail .rodata 0x801AF20C..0x801AF210 (stripped/unmatched pool). */
static const u32 __attribute__((section(".rodata"))) unk_801AF20C[1] = {
    0,
};
